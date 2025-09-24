#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <cstdlib>
#include "lulesh.h"

/////////////////////////////////////////////////////////////////////
Domain::Domain(Index_t colLoc, Index_t rowLoc, Index_t planeLoc,
               Index_t nx, Int_t tp, Int_t nr, Int_t balance, Int_t cost)
    : m_e_cut(Real_t(1.0e-7)),
      m_p_cut(Real_t(1.0e-7)),
      m_q_cut(Real_t(1.0e-7)),
      m_v_cut(Real_t(1.0e-10)),
      m_u_cut(Real_t(1.0e-7)),
      m_hgcoef(Real_t(3.0)),
      m_ss4o3(Real_t(4.0) / Real_t(3.0)),
      m_qstop(Real_t(1.0e+12)),
      m_monoq_max_slope(Real_t(1.0)),
      m_monoq_limiter_mult(Real_t(2.0)),
      m_qlc_monoq(Real_t(0.5)),
      m_qqc_monoq(Real_t(2.0) / Real_t(3.0)),
      m_qqc(Real_t(2.0)),
      m_eosvmax(Real_t(1.0e+9)),
      m_eosvmin(Real_t(1.0e-9)),
      m_pmin(Real_t(0.)),
      m_emin(Real_t(-1.0e+15)),
      m_dvovmax(Real_t(0.1)),
      m_refdens(Real_t(1.0)),
      //
      // set pointers to (potentially) "new'd" arrays to null to
      // simplify deallocation.
      //
      m_regNumList(0),
      m_nodeElemStart(0),
      m_nodeElemCornerList(0),
      m_regElemSize(0),
      m_regElemlist(0)
{
    Index_t edgeElems = nx;
    Index_t edgeNodes = edgeElems + 1;
    this->cost() = cost;

    m_tp = tp;

    ///////////////////////////////
    //   Initialize Sedov Mesh
    ///////////////////////////////

    // construct a uniform box for this processor

    m_colLoc = colLoc;
    m_rowLoc = rowLoc;
    m_planeLoc = planeLoc;

    m_sizeX = edgeElems;
    m_sizeY = edgeElems;
    m_sizeZ = edgeElems;
    m_numElem = edgeElems * edgeElems * edgeElems;

    m_numNode = edgeNodes * edgeNodes * edgeNodes;

    m_regNumList = new Index_t[numElem()]; // material indexset

    // Elem-centered
    AllocateElemPersistent(numElem());

    // Node-centered
    AllocateNodePersistent(numNode());

    SetupCommBuffers(edgeNodes);

    // Basic Field Initialization
    for (Index_t i = 0; i < numElem(); ++i)
    {
        e(i) = Real_t(0.0);
        p(i) = Real_t(0.0);
        q(i) = Real_t(0.0);
        ss(i) = Real_t(0.0);
    }

    // Note - v initializes to 1.0, not 0.0!
    for (Index_t i = 0; i < numElem(); ++i)
    {
        v(i) = Real_t(1.0);
    }

    for (Index_t i = 0; i < numNode(); ++i)
    {
        xd(i) = Real_t(0.0);
        yd(i) = Real_t(0.0);
        zd(i) = Real_t(0.0);
    }

    for (Index_t i = 0; i < numNode(); ++i)
    {
        xdd(i) = Real_t(0.0);
        ydd(i) = Real_t(0.0);
        zdd(i) = Real_t(0.0);
    }

    for (Index_t i = 0; i < numNode(); ++i)
    {
        nodalMass(i) = Real_t(0.0);
    }

    BuildMesh(nx, edgeNodes, edgeElems);

    SetupThreadSupportStructures();

    // Setup region index sets. For now, these are constant sized
    // throughout the run, but could be changed every cycle to
    // simulate effects of ALE on the lagrange solver
    CreateRegionIndexSets(nr, balance);

    // Setup symmetry nodesets
    SetupSymmetryPlanes(edgeNodes);

    // Setup element connectivities
    SetupElementConnectivities(edgeElems);

    // Setup symmetry planes and free surface boundary arrays
    SetupBoundaryConditions(edgeElems);

    // Setup defaults

    // These can be changed (requires recompile) if you want to run
    // with a fixed timestep, or to a different end time, but it's
    // probably easier/better to just run a fixed number of timesteps
    // using the -i flag in 2.x

    dtfixed() = Real_t(-1.0e-6); // Negative means use courant condition
    stoptime() = Real_t(1.0e-2); // *Real_t(edgeElems*tp/45.0) ;

    // Initial conditions
    deltatimemultlb() = Real_t(1.1);
    deltatimemultub() = Real_t(1.2);
    dtcourant() = Real_t(1.0e+20);
    dthydro() = Real_t(1.0e+20);
    dtmax() = Real_t(1.0e-2);
    time() = Real_t(0.);
    cycle() = Int_t(0);

    // initialize field data
    for (Index_t i = 0; i < numElem(); ++i)
    {
        Real_t x_local[8], y_local[8], z_local[8];
        Index_t *elemToNode = nodelist(i);
        for (Index_t lnode = 0; lnode < 8; ++lnode)
        {
            Index_t gnode = elemToNode[lnode];
            x_local[lnode] = x(gnode);
            y_local[lnode] = y(gnode);
            z_local[lnode] = z(gnode);
        }

        // volume calculations
        Real_t volume = CalcElemVolume(x_local, y_local, z_local);
        volo(i) = volume;
        elemMass(i) = volume;
        for (Index_t j = 0; j < 8; ++j)
        {
            Index_t idx = elemToNode[j];
            nodalMass(idx) += volume / Real_t(8.0);
        }
    }

    // deposit initial energy
    // An energy of 3.948746e+7 is correct for a problem with
    // 45 zones along a side - we need to scale it
    const Real_t ebase = Real_t(3.948746e+7);
    Real_t scale = (nx * m_tp) / Real_t(45.0);
    Real_t einit = ebase * scale * scale * scale;
    if (m_rowLoc + m_colLoc + m_planeLoc == 0)
    {
        // Dump into the first zone (which we know is in the corner)
        // of the domain that sits at the origin
        e(0) = einit;
    }
    // set initial deltatime base on analytic CFL calculation
    deltatime() = (Real_t(.5) * cbrt(volo(0))) / sqrt(Real_t(2.0) * einit);

} // End constructor

////////////////////////////////////////////////////////////////////////////////
Domain::~Domain()
{
    delete[] m_regNumList;
    delete[] m_nodeElemStart;
    delete[] m_nodeElemCornerList;
    delete[] m_regElemSize;
    for (Index_t i = 0; i < numReg(); ++i)
    {
        delete[] m_regElemlist[i];
    }
    delete[] m_regElemlist;
} // End destructor

////////////////////////////////////////////////////////////////////////////////
void Domain::AllocateNodePersistent(Int_t numNode)
{
    m_x.resize(numNode); // coordinates
    m_y.resize(numNode);
    m_z.resize(numNode);

    m_xd.resize(numNode); // velocities
    m_yd.resize(numNode);
    m_zd.resize(numNode);

    m_xdd.resize(numNode); // accelerations
    m_ydd.resize(numNode);
    m_zdd.resize(numNode);

    m_fx.resize(numNode); // forces
    m_fy.resize(numNode);
    m_fz.resize(numNode);

    m_nodalMass.resize(numNode); // mass
}

////////////////////////////////////////////////////////////////////////////////
void Domain::AllocateElemPersistent(Int_t numElem)
{
    m_nodelist.resize(8 * numElem);

    // elem connectivities through face
    m_lxim.resize(numElem);
    m_lxip.resize(numElem);
    m_letam.resize(numElem);
    m_letap.resize(numElem);
    m_lzetam.resize(numElem);
    m_lzetap.resize(numElem);

    m_elemBC.resize(numElem);

    m_e.resize(numElem);
    m_p.resize(numElem);

    m_q.resize(numElem);
    m_ql.resize(numElem);
    m_qq.resize(numElem);

    m_v.resize(numElem);

    m_volo.resize(numElem);
    m_delv.resize(numElem);
    m_vdov.resize(numElem);

    m_arealg.resize(numElem);

    m_ss.resize(numElem);

    m_elemMass.resize(numElem);

    m_vnew.resize(numElem);
}

////////////////////////////////////////////////////////////////////////////////
void Domain::AllocateGradients(Int_t numElem, Int_t allElem)
{
    // Position gradients
    m_delx_xi = Allocate<Real_t>(numElem);
    m_delx_eta = Allocate<Real_t>(numElem);
    m_delx_zeta = Allocate<Real_t>(numElem);

    // Velocity gradients
    m_delv_xi = Allocate<Real_t>(allElem);
    m_delv_eta = Allocate<Real_t>(allElem);
    m_delv_zeta = Allocate<Real_t>(allElem);
}

////////////////////////////////////////////////////////////////////////////////
void Domain::DeallocateGradients()
{
    Release(&m_delx_zeta);
    Release(&m_delx_eta);
    Release(&m_delx_xi);

    Release(&m_delv_zeta);
    Release(&m_delv_eta);
    Release(&m_delv_xi);
}

////////////////////////////////////////////////////////////////////////////////
void Domain::AllocateStrains(Int_t numElem)
{
    m_dxx = Allocate<Real_t>(numElem);
    m_dyy = Allocate<Real_t>(numElem);
    m_dzz = Allocate<Real_t>(numElem);
}

////////////////////////////////////////////////////////////////////////////////
void Domain::DeallocateStrains()
{
    Release(&m_dzz);
    Release(&m_dyy);
    Release(&m_dxx);
}

////////////////////////////////////////////////////////////////////////////////
void Domain::BuildMesh(Int_t nx, Int_t edgeNodes, Int_t edgeElems)
{
    Index_t meshEdgeElems = m_tp * nx;

    // initialize nodal coordinates
    Index_t nidx = 0;
    Real_t tz = Real_t(1.125) * Real_t(m_planeLoc * nx) / Real_t(meshEdgeElems);
    for (Index_t plane = 0; plane < edgeNodes; ++plane)
    {
        Real_t ty = Real_t(1.125) * Real_t(m_rowLoc * nx) / Real_t(meshEdgeElems);
        for (Index_t row = 0; row < edgeNodes; ++row)
        {
            Real_t tx = Real_t(1.125) * Real_t(m_colLoc * nx) / Real_t(meshEdgeElems);
            for (Index_t col = 0; col < edgeNodes; ++col)
            {
                x(nidx) = tx;
                y(nidx) = ty;
                z(nidx) = tz;
                ++nidx;
                // tx += ds ; // may accumulate roundoff...
                tx = Real_t(1.125) * Real_t(m_colLoc * nx + col + 1) / Real_t(meshEdgeElems);
            }
            // ty += ds ;  // may accumulate roundoff...
            ty = Real_t(1.125) * Real_t(m_rowLoc * nx + row + 1) / Real_t(meshEdgeElems);
        }
        // tz += ds ;  // may accumulate roundoff...
        tz = Real_t(1.125) * Real_t(m_planeLoc * nx + plane + 1) / Real_t(meshEdgeElems);
    }

    // embed hexehedral elements in nodal point lattice
    Index_t zidx = 0;
    nidx = 0;
    for (Index_t plane = 0; plane < edgeElems; ++plane)
    {
        for (Index_t row = 0; row < edgeElems; ++row)
        {
            for (Index_t col = 0; col < edgeElems; ++col)
            {
                Index_t *localNode = nodelist(zidx);
                localNode[0] = nidx;
                localNode[1] = nidx + 1;
                localNode[2] = nidx + edgeNodes + 1;
                localNode[3] = nidx + edgeNodes;
                localNode[4] = nidx + edgeNodes * edgeNodes;
                localNode[5] = nidx + edgeNodes * edgeNodes + 1;
                localNode[6] = nidx + edgeNodes * edgeNodes + edgeNodes + 1;
                localNode[7] = nidx + edgeNodes * edgeNodes + edgeNodes;
                ++zidx;
                ++nidx;
            }
            ++nidx;
        }
        nidx += edgeNodes;
    }
}

////////////////////////////////////////////////////////////////////////////////
void Domain::SetupThreadSupportStructures()
{
    Index_t numthreads = 1;

    if (numthreads > 1)
    {
        // set up node-centered indexing of elements
        Index_t *nodeElemCount = new Index_t[numNode()];

        for (Index_t i = 0; i < numNode(); ++i)
        {
            nodeElemCount[i] = 0;
        }

        for (Index_t i = 0; i < numElem(); ++i)
        {
            Index_t *nl = nodelist(i);
            for (Index_t j = 0; j < 8; ++j)
            {
                ++(nodeElemCount[nl[j]]);
            }
        }

        m_nodeElemStart = new Index_t[numNode() + 1];

        m_nodeElemStart[0] = 0;

        for (Index_t i = 1; i <= numNode(); ++i)
        {
            m_nodeElemStart[i] =
                m_nodeElemStart[i - 1] + nodeElemCount[i - 1];
        }

        m_nodeElemCornerList = new Index_t[m_nodeElemStart[numNode()]];

        for (Index_t i = 0; i < numNode(); ++i)
        {
            nodeElemCount[i] = 0;
        }

        for (Index_t i = 0; i < numElem(); ++i)
        {
            Index_t *nl = nodelist(i);
            for (Index_t j = 0; j < 8; ++j)
            {
                Index_t m = nl[j];
                Index_t k = i * 8 + j;
                Index_t offset = m_nodeElemStart[m] + nodeElemCount[m];
                m_nodeElemCornerList[offset] = k;
                ++(nodeElemCount[m]);
            }
        }

        Index_t clSize = m_nodeElemStart[numNode()];
        for (Index_t i = 0; i < clSize; ++i)
        {
            Index_t clv = m_nodeElemCornerList[i];
            if ((clv < 0) || (clv > numElem() * 8))
            {
                fprintf(stderr,
                        "AllocateNodeElemIndexes(): nodeElemCornerList entry out of range!\n");
                CkAbort("NodeElemCornerList out of range");
            }
        }

        delete[] nodeElemCount;
    }
}

////////////////////////////////////////////////////////////////////////////////
void Domain::SetupCommBuffers(Int_t edgeNodes)
{
    // allocate a buffer large enough for nodal ghost data
    Index_t maxEdgeSize = MAX(this->sizeX(), MAX(this->sizeY(), this->sizeZ())) + 1;
    m_maxPlaneSize = CACHE_ALIGN_REAL(maxEdgeSize * maxEdgeSize);
    m_maxEdgeSize = CACHE_ALIGN_REAL(maxEdgeSize);

    // assume communication to 6 neighbors by default
    m_rowMin = (m_rowLoc == 0) ? 0 : 1;
    m_rowMax = (m_rowLoc == m_tp - 1) ? 0 : 1;
    m_colMin = (m_colLoc == 0) ? 0 : 1;
    m_colMax = (m_colLoc == m_tp - 1) ? 0 : 1;
    m_planeMin = (m_planeLoc == 0) ? 0 : 1;
    m_planeMax = (m_planeLoc == m_tp - 1) ? 0 : 1;

    // Boundary nodesets
    if (m_colLoc == 0)
        m_symmX.resize(edgeNodes * edgeNodes);
    if (m_rowLoc == 0)
        m_symmY.resize(edgeNodes * edgeNodes);
    if (m_planeLoc == 0)
        m_symmZ.resize(edgeNodes * edgeNodes);
}

////////////////////////////////////////////////////////////////////////////////
void Domain::CreateRegionIndexSets(Int_t nr, Int_t balance)
{
    srand(m_colLoc + m_rowLoc + m_planeLoc);
    Index_t myRank = m_colLoc + m_rowLoc * tp() + m_planeLoc * tp() * tp();

    this->numReg() = nr;
    m_regElemSize = new Index_t[numReg()];
    m_regElemlist = new Index_t *[numReg()];
    Index_t nextIndex = 0;
    // if we only have one region just fill it
    //  Fill out the regNumList with material numbers, which are always
    //  the region index plus one
    if (numReg() == 1)
    {
        while (nextIndex < numElem())
        {
            this->regNumList(nextIndex) = 1;
            nextIndex++;
        }
        regElemSize(0) = 0;
    }
    // If we have more than one region distribute the elements.
    else
    {
        Int_t regionNum;
        Int_t regionVar;
        Int_t lastReg = -1;
        Int_t binSize;
        Index_t elements;
        Index_t runto = 0;
        Int_t costDenominator = 0;
        Int_t *regBinEnd = new Int_t[numReg()];
        // Determine the relative weights of all the regions.  This is based off the -b flag.  Balance is the value passed into b.
        for (Index_t i = 0; i < numReg(); ++i)
        {
            regElemSize(i) = 0;
            costDenominator += pow((i + 1), balance); // Total sum of all regions weights
            regBinEnd[i] = costDenominator;           // Chance of hitting a given region is (regBinEnd[i] - regBinEdn[i-1])/costDenominator
        }
        // Until all elements are assigned
        while (nextIndex < numElem())
        {
            // pick the region
            regionVar = rand() % costDenominator;
            Index_t i = 0;
            while (regionVar >= regBinEnd[i])
                i++;
            // rotate the regions based on MPI rank.  Rotation is Rank % NumRegions this makes each domain have a different region with
            // the highest representation
            regionNum = ((i + myRank) % numReg()) + 1;
            // make sure we don't pick the same region twice in a row
            while (regionNum == lastReg)
            {
                regionVar = rand() % costDenominator;
                i = 0;
                while (regionVar >= regBinEnd[i])
                    i++;
                regionNum = ((i + myRank) % numReg()) + 1;
            }
            // Pick the bin size of the region and determine the number of elements.
            binSize = rand() % 1000;
            if (binSize < 773)
            {
                elements = rand() % 15 + 1;
            }
            else if (binSize < 937)
            {
                elements = rand() % 16 + 16;
            }
            else if (binSize < 970)
            {
                elements = rand() % 32 + 32;
            }
            else if (binSize < 974)
            {
                elements = rand() % 64 + 64;
            }
            else if (binSize < 978)
            {
                elements = rand() % 128 + 128;
            }
            else if (binSize < 981)
            {
                elements = rand() % 256 + 256;
            }
            else
                elements = rand() % 1537 + 512;
            runto = elements + nextIndex;
            // Store the elements.  If we hit the end before we run out of elements then just stop.
            while (nextIndex < runto && nextIndex < numElem())
            {
                this->regNumList(nextIndex) = regionNum;
                nextIndex++;
            }
            lastReg = regionNum;
        }

        delete[] regBinEnd;
    }
    // Convert regNumList to region index sets
    // First, count size of each region
    for (Index_t i = 0; i < numElem(); ++i)
    {
        int r = this->regNumList(i) - 1; // region index == regnum-1
        regElemSize(r)++;
    }
    // Second, allocate each region index set
    for (Index_t i = 0; i < numReg(); ++i)
    {
        m_regElemlist[i] = new Index_t[regElemSize(i)];
        regElemSize(i) = 0;
    }
    // Third, fill index sets
    for (Index_t i = 0; i < numElem(); ++i)
    {
        Index_t r = regNumList(i) - 1;     // region index == regnum-1
        Index_t regndx = regElemSize(r)++; // Note increment
        regElemlist(r, regndx) = i;
    }
}

/////////////////////////////////////////////////////////////
void Domain::SetupSymmetryPlanes(Int_t edgeNodes)
{
    Index_t nidx = 0;
    for (Index_t i = 0; i < edgeNodes; ++i)
    {
        Index_t planeInc = i * edgeNodes * edgeNodes;
        Index_t rowInc = i * edgeNodes;
        for (Index_t j = 0; j < edgeNodes; ++j)
        {
            if (m_planeLoc == 0)
            {
                m_symmZ[nidx] = rowInc + j;
            }
            if (m_rowLoc == 0)
            {
                m_symmY[nidx] = planeInc + j;
            }
            if (m_colLoc == 0)
            {
                m_symmX[nidx] = planeInc + j * edgeNodes;
            }
            ++nidx;
        }
    }
}

/////////////////////////////////////////////////////////////
void Domain::SetupElementConnectivities(Int_t edgeElems)
{
    lxim(0) = 0;
    for (Index_t i = 1; i < numElem(); ++i)
    {
        lxim(i) = i - 1;
        lxip(i - 1) = i;
    }
    lxip(numElem() - 1) = numElem() - 1;

    for (Index_t i = 0; i < edgeElems; ++i)
    {
        letam(i) = i;
        letap(numElem() - edgeElems + i) = numElem() - edgeElems + i;
    }
    for (Index_t i = edgeElems; i < numElem(); ++i)
    {
        letam(i) = i - edgeElems;
        letap(i - edgeElems) = i;
    }

    for (Index_t i = 0; i < edgeElems * edgeElems; ++i)
    {
        lzetam(i) = i;
        lzetap(numElem() - edgeElems * edgeElems + i) = numElem() - edgeElems * edgeElems + i;
    }
    for (Index_t i = edgeElems * edgeElems; i < numElem(); ++i)
    {
        lzetam(i) = i - edgeElems * edgeElems;
        lzetap(i - edgeElems * edgeElems) = i;
    }
}

/////////////////////////////////////////////////////////////
void Domain::SetupBoundaryConditions(Int_t edgeElems)
{
    Index_t ghostIdx[6]; // offsets to ghost locations

    // set up boundary condition information
    for (Index_t i = 0; i < numElem(); ++i)
    {
        elemBC(i) = Int_t(0);
    }

    for (Index_t i = 0; i < 6; ++i)
    {
        ghostIdx[i] = INT_MIN;
    }

    Int_t pidx = numElem();
    if (m_planeMin != 0)
    {
        ghostIdx[0] = pidx;
        pidx += sizeX() * sizeY();
    }

    if (m_planeMax != 0)
    {
        ghostIdx[1] = pidx;
        pidx += sizeX() * sizeY();
    }

    if (m_rowMin != 0)
    {
        ghostIdx[2] = pidx;
        pidx += sizeX() * sizeZ();
    }

    if (m_rowMax != 0)
    {
        ghostIdx[3] = pidx;
        pidx += sizeX() * sizeZ();
    }

    if (m_colMin != 0)
    {
        ghostIdx[4] = pidx;
        pidx += sizeY() * sizeZ();
    }

    if (m_colMax != 0)
    {
        ghostIdx[5] = pidx;
    }

    // symmetry plane or free surface BCs
    for (Index_t i = 0; i < edgeElems; ++i)
    {
        Index_t planeInc = i * edgeElems * edgeElems;
        Index_t rowInc = i * edgeElems;
        for (Index_t j = 0; j < edgeElems; ++j)
        {
            if (m_planeLoc == 0)
            {
                elemBC(rowInc + j) |= ZETA_M_SYMM;
            }
            else
            {
                elemBC(rowInc + j) |= ZETA_M_COMM;
                lzetam(rowInc + j) = ghostIdx[0] + rowInc + j;
            }

            if (m_planeLoc == m_tp - 1)
            {
                elemBC(rowInc + j + numElem() - edgeElems * edgeElems) |=
                    ZETA_P_FREE;
            }
            else
            {
                elemBC(rowInc + j + numElem() - edgeElems * edgeElems) |=
                    ZETA_P_COMM;
                lzetap(rowInc + j + numElem() - edgeElems * edgeElems) =
                    ghostIdx[1] + rowInc + j;
            }

            if (m_rowLoc == 0)
            {
                elemBC(planeInc + j) |= ETA_M_SYMM;
            }
            else
            {
                elemBC(planeInc + j) |= ETA_M_COMM;
                letam(planeInc + j) = ghostIdx[2] + rowInc + j;
            }

            if (m_rowLoc == m_tp - 1)
            {
                elemBC(planeInc + j + edgeElems * edgeElems - edgeElems) |=
                    ETA_P_FREE;
            }
            else
            {
                elemBC(planeInc + j + edgeElems * edgeElems - edgeElems) |=
                    ETA_P_COMM;
                letap(planeInc + j + edgeElems * edgeElems - edgeElems) =
                    ghostIdx[3] + rowInc + j;
            }

            if (m_colLoc == 0)
            {
                elemBC(planeInc + j * edgeElems) |= XI_M_SYMM;
            }
            else
            {
                elemBC(planeInc + j * edgeElems) |= XI_M_COMM;
                lxim(planeInc + j * edgeElems) = ghostIdx[4] + rowInc + j;
            }

            if (m_colLoc == m_tp - 1)
            {
                elemBC(planeInc + j * edgeElems + edgeElems - 1) |= XI_P_FREE;
            }
            else
            {
                elemBC(planeInc + j * edgeElems + edgeElems - 1) |= XI_P_COMM;
                lxip(planeInc + j * edgeElems + edgeElems - 1) =
                    ghostIdx[5] + rowInc + j;
            }
        }
    }
}

///////////////////////////////////////////////////////////////////////////
void InitMeshDecomp(Int_t numRanks, Int_t myRank,
                    Int_t *col, Int_t *row, Int_t *plane, Int_t *side)
{
    Int_t testProcs;
    Int_t dx, dy, dz;
    Int_t myDom;

    // Assume cube processor layout for now
    testProcs = Int_t(cbrt(Real_t(numRanks)) + 0.5);
    if (testProcs * testProcs * testProcs != numRanks)
    {
        CkPrintf("Num processors must be a cube of an integer (1, 8, 27, ...)\n");
        CkAbort("Invalid processor count");
    }
    if (sizeof(Real_t) != 4 && sizeof(Real_t) != 8)
    {
        CkPrintf("Operations only support float and double right now...\n");
        CkAbort("Invalid Real_t size");
    }
    if (MAX_FIELDS_PER_COMM > CACHE_COHERENCE_PAD_REAL)
    {
        CkPrintf("corner element comm buffers too small.  Fix code.\n");
        CkAbort("Comm buffer size error");
    }

    dx = testProcs;
    dy = testProcs;
    dz = testProcs;

    // temporary test
    if (dx * dy * dz != numRanks)
    {
        CkPrintf("error -- must have as many domains as procs\n");
        CkAbort("Domain/proc mismatch");
    }
    Int_t remainder = dx * dy * dz % numRanks;
    if (myRank < remainder)
    {
        myDom = myRank * (1 + (dx * dy * dz / numRanks));
    }
    else
    {
        myDom = remainder * (1 + (dx * dy * dz / numRanks)) +
                (myRank - remainder) * (dx * dy * dz / numRanks);
    }

    *col = myDom % dx;
    *row = (myDom / dx) % dy;
    *plane = myDom / (dx * dy);
    *side = testProcs;

    return;
}

////////////////////////////////////////////////////////////////////////////////
// Migration and Load Balancing Support
////////////////////////////////////////////////////////////////////////////////

// Migration constructor for Domain
// Domain::Domain(CkMigrateMessage *msg)
// {
//     // Initialize all pointers to null - they will be set during pup
//     m_regElemSize = nullptr;
//     m_regNumList = nullptr;
//     m_regElemlist = nullptr;
//     m_nodelist = nullptr;
//     m_lxim = nullptr;
//     m_lxip = nullptr;
//     m_letam = nullptr;
//     m_letap = nullptr;
//     m_lzetam = nullptr;
//     m_lzetap = nullptr;
//     m_elemBC = nullptr;
//     m_e = nullptr;
//     m_p = nullptr;
//     m_q = nullptr;
//     m_ql = nullptr;
//     m_qq = nullptr;
//     m_v = nullptr;
//     m_volo = nullptr;
//     m_vnew = nullptr;
//     m_delv = nullptr;
//     m_vdov = nullptr;
//     m_arealg = nullptr;
//     m_ss = nullptr;
//     m_elemMass = nullptr;
//     m_x = nullptr;
//     m_y = nullptr;
//     m_z = nullptr;
//     m_xd = nullptr;
//     m_yd = nullptr;
//     m_zd = nullptr;
//     m_xdd = nullptr;
//     m_ydd = nullptr;
//     m_zdd = nullptr;
//     m_fx = nullptr;
//     m_fy = nullptr;
//     m_fz = nullptr;
//     m_nodalMass = nullptr;
//     m_symmX = nullptr;
//     m_symmY = nullptr;
//     m_symmZ = nullptr;
//     m_dxx = nullptr;
//     m_dyy = nullptr;
//     m_dzz = nullptr;
//     m_delx_xi = nullptr;
//     m_delx_eta = nullptr;
//     m_delx_zeta = nullptr;
//     m_delv_xi = nullptr;
//     m_delv_eta = nullptr;
//     m_delv_zeta = nullptr;
// }

// Pup function for Domain serialization
// void Domain::pup(PUP::er &p)
// {
//     // Pup basic parameters
//     p | m_e_cut;
//     p | m_p_cut;
//     p | m_q_cut;
//     p | m_v_cut;
//     p | m_u_cut;
//     p | m_hgcoef;
//     p | m_ss4o3;
//     p | m_qstop;
//     p | m_monoq_max_slope;
//     p | m_monoq_limiter_mult;
//     p | m_qlc_monoq;
//     p | m_qqc_monoq;
//     p | m_qqc;
//     p | m_eosvmax;
//     p | m_eosvmin;
//     p | m_pmin;
//     p | m_emin;
//     p | m_dvovmax;
//     p | m_refdens;
//
//     // Pup domain size parameters
//     p | m_sizeX;
//     p | m_sizeY;
//     p | m_sizeZ;
//     p | m_numReg;
//     p | m_cost;
//     p | m_numElem;
//     p | m_numNode;
//
//     // Pup time parameters
//     p | m_deltatime;
//     p | m_deltatimemultlb;
//     p | m_deltatimemultub;
//     p | m_dtcourant;
//     p | m_dthydro;
//     p | m_dtmax;
//     p | m_time;
//     p | m_cycle;
//
//     // Pup location parameters
//     p | m_colLoc;
//     p | m_rowLoc;
//     p | m_planeLoc;
//     p | m_tp;
//     p | m_balance;
//
//     // Handle dynamic arrays
//     if (p.isUnpacking()) {
//         // Allocate arrays during unpacking
//         if (m_numElem > 0) {
//             AllocateElemPersistent(m_numElem);
//         }
//         if (m_numNode > 0) {
//             AllocateNodePersistent(m_numNode);
//         }
//
//         // Allocate region arrays
//         if (m_numReg > 0) {
//             m_regElemSize = Allocate<Index_t>(m_numReg);
//             m_regNumList = Allocate<Index_t>(m_numReg);
//
//             // Calculate total region elements
//             Int_t regElemTotal = 0;
//             for (Index_t r = 0; r < m_numReg; ++r) {
//                 regElemTotal += m_regElemSize[r];
//             }
//             if (regElemTotal > 0) {
//                 m_regElemlist = Allocate<Index_t>(regElemTotal);
//             }
//         }
//     }
//
//     // Pup region data
//     if (m_numReg > 0) {
//         PUParray(p, m_regElemSize, m_numReg);
//         PUParray(p, m_regNumList, m_numReg);
//
//         // Calculate total region elements for pup
//         Int_t regElemTotal = 0;
//         for (Index_t r = 0; r < m_numReg; ++r) {
//             regElemTotal += m_regElemSize[r];
//         }
//         if (regElemTotal > 0) {
//             PUParray(p, m_regElemlist, regElemTotal);
//         }
//     }
//
//     // Pup element data
//     if (m_numElem > 0) {
//         PUParray(p, m_nodelist, 8 * m_numElem);
//         PUParray(p, m_lxim, m_numElem);
//         PUParray(p, m_lxip, m_numElem);
//         PUParray(p, m_letam, m_numElem);
//         PUParray(p, m_letap, m_numElem);
//         PUParray(p, m_lzetam, m_numElem);
//         PUParray(p, m_lzetap, m_numElem);
//         PUParray(p, m_elemBC, m_numElem);
//         PUParray(p, m_e, m_numElem);
//         PUParray(p, m_p, m_numElem);
//         PUParray(p, m_q, m_numElem);
//         PUParray(p, m_ql, m_numElem);
//         PUParray(p, m_qq, m_numElem);
//         PUParray(p, m_v, m_numElem);
//         PUParray(p, m_volo, m_numElem);
//         PUParray(p, m_vnew, m_numElem);
//         PUParray(p, m_delv, m_numElem);
//         PUParray(p, m_vdov, m_numElem);
//         PUParray(p, m_arealg, m_numElem);
//         PUParray(p, m_ss, m_numElem);
//         PUParray(p, m_elemMass, m_numElem);
//         PUParray(p, m_dxx, m_numElem);
//         PUParray(p, m_dyy, m_numElem);
//         PUParray(p, m_dzz, m_numElem);
//     }
//
//     // Pup node data
//     if (m_numNode > 0) {
//         PUParray(p, m_x, m_numNode);
//         PUParray(p, m_y, m_numNode);
//         PUParray(p, m_z, m_numNode);
//         PUParray(p, m_xd, m_numNode);
//         PUParray(p, m_yd, m_numNode);
//         PUParray(p, m_zd, m_numNode);
//         PUParray(p, m_xdd, m_numNode);
//         PUParray(p, m_ydd, m_numNode);
//         PUParray(p, m_zdd, m_numNode);
//         PUParray(p, m_fx, m_numNode);
//         PUParray(p, m_fy, m_numNode);
//         PUParray(p, m_fz, m_numNode);
//         PUParray(p, m_nodalMass, m_numNode);
//     }
//
//     // Pup boundary condition arrays
//     Index_t numSymmX = m_sizeY * m_sizeZ;
//     Index_t numSymmY = m_sizeX * m_sizeZ;
//     Index_t numSymmZ = m_sizeX * m_sizeY;
//
//     if (p.isUnpacking()) {
//         if (numSymmX > 0) m_symmX = Allocate<Index_t>(numSymmX);
//         if (numSymmY > 0) m_symmY = Allocate<Index_t>(numSymmY);
//         if (numSymmZ > 0) m_symmZ = Allocate<Index_t>(numSymmZ);
//     }
//
//     if (numSymmX > 0) PUParray(p, m_symmX, numSymmX);
//     if (numSymmY > 0) PUParray(p, m_symmY, numSymmY);
//     if (numSymmZ > 0) PUParray(p, m_symmZ, numSymmZ);
//
//     // Note: Gradient arrays (m_delx_xi, etc.) are temporary and allocated/deallocated
//     // during computation, so we don't need to pup them
// }
