/*
  LULESH 2.0 Computational Kernels - Charm++ Version

  Contains all the computational routines adapted from the original
  MPI version, with MPI communication calls removed or replaced with
  Charm++ communication patterns.
*/

#include "lulesh.h"
#include <climits>
#include <vector>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <iostream>

/* Work Routines */

void TimeIncrement(Domain &domain)
{
    Real_t targetdt = domain.stoptime() - domain.time();

    if ((domain.dtfixed() <= Real_t(0.0)) && (domain.cycle() != Int_t(0)))
    {
        Real_t ratio;
        Real_t olddt = domain.deltatime();

        /* This will require a reduction in parallel */
        Real_t gnewdt = Real_t(1.0e+20);
        Real_t newdt;
        if (domain.dtcourant() < gnewdt)
        {
            gnewdt = domain.dtcourant() / Real_t(2.0);
        }
        if (domain.dthydro() < gnewdt)
        {
            gnewdt = domain.dthydro() * Real_t(2.0) / Real_t(3.0);
        }

        // In Charm++, this would be handled by a reduction
        // For now, use local value
        newdt = gnewdt;

        ratio = newdt / olddt;
        if (ratio >= Real_t(1.0))
        {
            if (ratio < domain.deltatimemultlb())
            {
                newdt = olddt;
            }
            else if (ratio > domain.deltatimemultub())
            {
                newdt = olddt * domain.deltatimemultub();
            }
        }

        if (newdt > domain.dtmax())
        {
            newdt = domain.dtmax();
        }
        domain.deltatime() = newdt;
    }

    /* TRY TO PREVENT VERY SMALL SCALING ON THE NEXT CYCLE */
    if ((targetdt > domain.deltatime()) &&
        (targetdt < (Real_t(4.0) * domain.deltatime() / Real_t(3.0))))
    {
        targetdt = Real_t(2.0) * domain.deltatime() / Real_t(3.0);
    }

    if (targetdt < domain.deltatime())
    {
        domain.deltatime() = targetdt;
    }

    domain.time() += domain.deltatime();

    ++domain.cycle();
}

/******************************************/

void CollectDomainNodesToElemNodes(Domain &domain,
                                   const Index_t *elemToNode,
                                   Real_t elemX[8],
                                   Real_t elemY[8],
                                   Real_t elemZ[8])
{
    Index_t nd0i = elemToNode[0];
    Index_t nd1i = elemToNode[1];
    Index_t nd2i = elemToNode[2];
    Index_t nd3i = elemToNode[3];
    Index_t nd4i = elemToNode[4];
    Index_t nd5i = elemToNode[5];
    Index_t nd6i = elemToNode[6];
    Index_t nd7i = elemToNode[7];

    elemX[0] = domain.x(nd0i);
    elemX[1] = domain.x(nd1i);
    elemX[2] = domain.x(nd2i);
    elemX[3] = domain.x(nd3i);
    elemX[4] = domain.x(nd4i);
    elemX[5] = domain.x(nd5i);
    elemX[6] = domain.x(nd6i);
    elemX[7] = domain.x(nd7i);

    elemY[0] = domain.y(nd0i);
    elemY[1] = domain.y(nd1i);
    elemY[2] = domain.y(nd2i);
    elemY[3] = domain.y(nd3i);
    elemY[4] = domain.y(nd4i);
    elemY[5] = domain.y(nd5i);
    elemY[6] = domain.y(nd6i);
    elemY[7] = domain.y(nd7i);

    elemZ[0] = domain.z(nd0i);
    elemZ[1] = domain.z(nd1i);
    elemZ[2] = domain.z(nd2i);
    elemZ[3] = domain.z(nd3i);
    elemZ[4] = domain.z(nd4i);
    elemZ[5] = domain.z(nd5i);
    elemZ[6] = domain.z(nd6i);
    elemZ[7] = domain.z(nd7i);
}

/******************************************/

void InitStressTermsForElems(Domain &domain,
                             Real_t *sigxx, Real_t *sigyy, Real_t *sigzz,
                             Index_t numElem)
{
    //
    // pull in the stresses appropriate to the hydro integration
    //

    for (Index_t i = 0; i < numElem; ++i)
    {
        sigxx[i] = sigyy[i] = sigzz[i] = -domain.p(i) - domain.q(i);
    }
}

/******************************************/

void CalcElemShapeFunctionDerivatives(Real_t const x[],
                                      Real_t const y[],
                                      Real_t const z[],
                                      Real_t b[][8],
                                      Real_t *const volume)
{
    const Real_t x0 = x[0];
    const Real_t x1 = x[1];
    const Real_t x2 = x[2];
    const Real_t x3 = x[3];
    const Real_t x4 = x[4];
    const Real_t x5 = x[5];
    const Real_t x6 = x[6];
    const Real_t x7 = x[7];

    const Real_t y0 = y[0];
    const Real_t y1 = y[1];
    const Real_t y2 = y[2];
    const Real_t y3 = y[3];
    const Real_t y4 = y[4];
    const Real_t y5 = y[5];
    const Real_t y6 = y[6];
    const Real_t y7 = y[7];

    const Real_t z0 = z[0];
    const Real_t z1 = z[1];
    const Real_t z2 = z[2];
    const Real_t z3 = z[3];
    const Real_t z4 = z[4];
    const Real_t z5 = z[5];
    const Real_t z6 = z[6];
    const Real_t z7 = z[7];

    Real_t fjxxi, fjxet, fjxze;
    Real_t fjyxi, fjyet, fjyze;
    Real_t fjzxi, fjzet, fjzze;
    Real_t cjxxi, cjxet, cjxze;
    Real_t cjyxi, cjyet, cjyze;
    Real_t cjzxi, cjzet, cjzze;

    fjxxi = Real_t(.125) * ((x6 - x0) + (x5 - x3) - (x7 - x1) - (x4 - x2));
    fjxet = Real_t(.125) * ((x6 - x0) - (x5 - x3) + (x7 - x1) - (x4 - x2));
    fjxze = Real_t(.125) * ((x6 - x0) + (x5 - x3) + (x7 - x1) + (x4 - x2));

    fjyxi = Real_t(.125) * ((y6 - y0) + (y5 - y3) - (y7 - y1) - (y4 - y2));
    fjyet = Real_t(.125) * ((y6 - y0) - (y5 - y3) + (y7 - y1) - (y4 - y2));
    fjyze = Real_t(.125) * ((y6 - y0) + (y5 - y3) + (y7 - y1) + (y4 - y2));

    fjzxi = Real_t(.125) * ((z6 - z0) + (z5 - z3) - (z7 - z1) - (z4 - z2));
    fjzet = Real_t(.125) * ((z6 - z0) - (z5 - z3) + (z7 - z1) - (z4 - z2));
    fjzze = Real_t(.125) * ((z6 - z0) + (z5 - z3) + (z7 - z1) + (z4 - z2));

    /* compute cofactors */
    cjxxi = (fjyet * fjzze) - (fjzet * fjyze);
    cjxet = -(fjyxi * fjzze) + (fjzxi * fjyze);
    cjxze = (fjyxi * fjzet) - (fjzxi * fjyet);

    cjyxi = -(fjxet * fjzze) + (fjzet * fjxze);
    cjyet = (fjxxi * fjzze) - (fjzxi * fjxze);
    cjyze = -(fjxxi * fjzet) + (fjzxi * fjxet);

    cjzxi = (fjxet * fjyze) - (fjyet * fjxze);
    cjzet = -(fjxxi * fjyze) + (fjyxi * fjxze);
    cjzze = (fjxxi * fjyet) - (fjyxi * fjxet);

    /* calculate partials :
       this need only be done for l = 0,1,2,3   since , by symmetry ,
       (6,7,4,5) = - (0,1,2,3) .
    */
    b[0][0] = -cjxxi - cjxet - cjxze;
    b[0][1] = cjxxi - cjxet - cjxze;
    b[0][2] = cjxxi + cjxet - cjxze;
    b[0][3] = -cjxxi + cjxet - cjxze;
    b[0][4] = -b[0][2];
    b[0][5] = -b[0][3];
    b[0][6] = -b[0][0];
    b[0][7] = -b[0][1];

    b[1][0] = -cjyxi - cjyet - cjyze;
    b[1][1] = cjyxi - cjyet - cjyze;
    b[1][2] = cjyxi + cjyet - cjyze;
    b[1][3] = -cjyxi + cjyet - cjyze;
    b[1][4] = -b[1][2];
    b[1][5] = -b[1][3];
    b[1][6] = -b[1][0];
    b[1][7] = -b[1][1];

    b[2][0] = -cjzxi - cjzet - cjzze;
    b[2][1] = cjzxi - cjzet - cjzze;
    b[2][2] = cjzxi + cjzet - cjzze;
    b[2][3] = -cjzxi + cjzet - cjzze;
    b[2][4] = -b[2][2];
    b[2][5] = -b[2][3];
    b[2][6] = -b[2][0];
    b[2][7] = -b[2][1];

    /* calculate jacobian determinant (volume) */
    *volume = Real_t(8.) * (fjxet * cjxet + fjyet * cjyet + fjzet * cjzet);
}

/******************************************/

void SumElemFaceNormal(Real_t *normalX0, Real_t *normalY0, Real_t *normalZ0,
                       Real_t *normalX1, Real_t *normalY1, Real_t *normalZ1,
                       Real_t *normalX2, Real_t *normalY2, Real_t *normalZ2,
                       Real_t *normalX3, Real_t *normalY3, Real_t *normalZ3,
                       const Real_t x0, const Real_t y0, const Real_t z0,
                       const Real_t x1, const Real_t y1, const Real_t z1,
                       const Real_t x2, const Real_t y2, const Real_t z2,
                       const Real_t x3, const Real_t y3, const Real_t z3)
{
    Real_t bisectX0 = Real_t(0.5) * (x3 + x2 - x1 - x0);
    Real_t bisectY0 = Real_t(0.5) * (y3 + y2 - y1 - y0);
    Real_t bisectZ0 = Real_t(0.5) * (z3 + z2 - z1 - z0);
    Real_t bisectX1 = Real_t(0.5) * (x2 + x1 - x3 - x0);
    Real_t bisectY1 = Real_t(0.5) * (y2 + y1 - y3 - y0);
    Real_t bisectZ1 = Real_t(0.5) * (z2 + z1 - z3 - z0);
    Real_t areaX = Real_t(0.25) * (bisectY0 * bisectZ1 - bisectZ0 * bisectY1);
    Real_t areaY = Real_t(0.25) * (bisectZ0 * bisectX1 - bisectX0 * bisectZ1);
    Real_t areaZ = Real_t(0.25) * (bisectX0 * bisectY1 - bisectY0 * bisectX1);

    *normalX0 += areaX;
    *normalX1 += areaX;
    *normalX2 += areaX;
    *normalX3 += areaX;

    *normalY0 += areaY;
    *normalY1 += areaY;
    *normalY2 += areaY;
    *normalY3 += areaY;

    *normalZ0 += areaZ;
    *normalZ1 += areaZ;
    *normalZ2 += areaZ;
    *normalZ3 += areaZ;
}

/******************************************/

void CalcElemNodeNormals(Real_t pfx[8],
                         Real_t pfy[8],
                         Real_t pfz[8],
                         const Real_t x[8],
                         const Real_t y[8],
                         const Real_t z[8])
{
    for (Index_t i = 0; i < 8; ++i)
    {
        pfx[i] = Real_t(0.0);
        pfy[i] = Real_t(0.0);
        pfz[i] = Real_t(0.0);
    }
    /* evaluate face one: nodes 0, 1, 2, 3 */
    SumElemFaceNormal(&pfx[0], &pfy[0], &pfz[0],
                      &pfx[1], &pfy[1], &pfz[1],
                      &pfx[2], &pfy[2], &pfz[2],
                      &pfx[3], &pfy[3], &pfz[3],
                      x[0], y[0], z[0], x[1], y[1], z[1],
                      x[2], y[2], z[2], x[3], y[3], z[3]);
    /* evaluate face two: nodes 0, 4, 5, 1 */
    SumElemFaceNormal(&pfx[0], &pfy[0], &pfz[0],
                      &pfx[4], &pfy[4], &pfz[4],
                      &pfx[5], &pfy[5], &pfz[5],
                      &pfx[1], &pfy[1], &pfz[1],
                      x[0], y[0], z[0], x[4], y[4], z[4],
                      x[5], y[5], z[5], x[1], y[1], z[1]);
    /* evaluate face three: nodes 1, 5, 6, 2 */
    SumElemFaceNormal(&pfx[1], &pfy[1], &pfz[1],
                      &pfx[5], &pfy[5], &pfz[5],
                      &pfx[6], &pfy[6], &pfz[6],
                      &pfx[2], &pfy[2], &pfz[2],
                      x[1], y[1], z[1], x[5], y[5], z[5],
                      x[6], y[6], z[6], x[2], y[2], z[2]);
    /* evaluate face four: nodes 2, 6, 7, 3 */
    SumElemFaceNormal(&pfx[2], &pfy[2], &pfz[2],
                      &pfx[6], &pfy[6], &pfz[6],
                      &pfx[7], &pfy[7], &pfz[7],
                      &pfx[3], &pfy[3], &pfz[3],
                      x[2], y[2], z[2], x[6], y[6], z[6],
                      x[7], y[7], z[7], x[3], y[3], z[3]);
    /* evaluate face five: nodes 3, 7, 4, 0 */
    SumElemFaceNormal(&pfx[3], &pfy[3], &pfz[3],
                      &pfx[7], &pfy[7], &pfz[7],
                      &pfx[4], &pfy[4], &pfz[4],
                      &pfx[0], &pfy[0], &pfz[0],
                      x[3], y[3], z[3], x[7], y[7], z[7],
                      x[4], y[4], z[4], x[0], y[0], z[0]);
    /* evaluate face six: nodes 4, 7, 6, 5 */
    SumElemFaceNormal(&pfx[4], &pfy[4], &pfz[4],
                      &pfx[7], &pfy[7], &pfz[7],
                      &pfx[6], &pfy[6], &pfz[6],
                      &pfx[5], &pfy[5], &pfz[5],
                      x[4], y[4], z[4], x[7], y[7], z[7],
                      x[6], y[6], z[6], x[5], y[5], z[5]);
}

/******************************************/

void SumElemStressesToNodeForces(const Real_t B[][8],
                                 const Real_t stress_xx,
                                 const Real_t stress_yy,
                                 const Real_t stress_zz,
                                 Real_t fx[], Real_t fy[], Real_t fz[])
{
    for (Index_t i = 0; i < 8; i++)
    {
        fx[i] = -(stress_xx * B[0][i]);
        fy[i] = -(stress_yy * B[1][i]);
        fz[i] = -(stress_zz * B[2][i]);
    }
}

/******************************************/

void IntegrateStressForElems(Domain &domain,
                             Real_t *sigxx, Real_t *sigyy, Real_t *sigzz,
                             Real_t *determ, Index_t numElem, Index_t numNode)
{
    Index_t numthreads = 1;

    Index_t numElem8 = numElem * 8;
    Real_t *fx_elem;
    Real_t *fy_elem;
    Real_t *fz_elem;
    Real_t fx_local[8];
    Real_t fy_local[8];
    Real_t fz_local[8];

    if (numthreads > 1)
    {
        fx_elem = Allocate<Real_t>(numElem8);
        fy_elem = Allocate<Real_t>(numElem8);
        fz_elem = Allocate<Real_t>(numElem8);
    }
    // loop over all elements

    for (Index_t k = 0; k < numElem; ++k)
    {
        const Index_t *const elemToNode = domain.nodelist(k);
        Real_t B[3][8]; // shape function derivatives
        Real_t x_local[8];
        Real_t y_local[8];
        Real_t z_local[8];

        // get nodal coordinates from global arrays and copy into local arrays.
        for (Index_t lnode = 0; lnode < 8; ++lnode)
        {
            Index_t gnode = elemToNode[lnode];
            x_local[lnode] = domain.x(gnode);
            y_local[lnode] = domain.y(gnode);
            z_local[lnode] = domain.z(gnode);
        }

        // Volume calculation involves extra work for numerical consistency
        CalcElemShapeFunctionDerivatives(x_local, y_local, z_local,
                                         B, &determ[k]);

        CalcElemNodeNormals(B[0], B[1], B[2],
                            x_local, y_local, z_local);

        if (numthreads > 1)
        {
            // Eliminate thread writing conflicts at the nodes by giving
            // each element its own copy to write to
            SumElemStressesToNodeForces(B, sigxx[k], sigyy[k], sigzz[k],
                                        &fx_elem[k * 8],
                                        &fy_elem[k * 8],
                                        &fz_elem[k * 8]);
        }
        else
        {
            SumElemStressesToNodeForces(B, sigxx[k], sigyy[k], sigzz[k],
                                        fx_local, fy_local, fz_local);

            // copy nodal force contributions to global force arrray.
            for (Index_t lnode = 0; lnode < 8; ++lnode)
            {
                Index_t gnode = elemToNode[lnode];
                domain.fx(gnode) += fx_local[lnode];
                domain.fy(gnode) += fy_local[lnode];
                domain.fz(gnode) += fz_local[lnode];
            }
        }
    }

    if (numthreads > 1)
    {
        // If threaded, then we need to copy the data out of the temporary
        // arrays used above into the final forces field
        for (Index_t gnode = 0; gnode < numNode; ++gnode)
        {
            Index_t count = domain.nodeElemCount(gnode);
            Index_t *cornerList = domain.nodeElemCornerList(gnode);
            Real_t fx_tmp = Real_t(0.0);
            Real_t fy_tmp = Real_t(0.0);
            Real_t fz_tmp = Real_t(0.0);
            for (Index_t i = 0; i < count; ++i)
            {
                Index_t ielem = cornerList[i];
                fx_tmp += fx_elem[ielem];
                fy_tmp += fy_elem[ielem];
                fz_tmp += fz_elem[ielem];
            }
            domain.fx(gnode) = fx_tmp;
            domain.fy(gnode) = fy_tmp;
            domain.fz(gnode) = fz_tmp;
        }
        Release(&fz_elem);
        Release(&fy_elem);
        Release(&fx_elem);
    }
}

/******************************************/

void CalcVolumeForceForElems(Domain &domain)
{
    Index_t numElem = domain.numElem();

    if (numElem != 0)
    {
        Real_t hgcoef = domain.hgcoef();
        Real_t *sigxx = Allocate<Real_t>(numElem);
        Real_t *sigyy = Allocate<Real_t>(numElem);
        Real_t *sigzz = Allocate<Real_t>(numElem);
        Real_t *determ = Allocate<Real_t>(numElem);

        /* Sum contributions to total stress tensor */
        InitStressTermsForElems(domain, sigxx, sigyy, sigzz, numElem);

        // call elemlib stress integration loop to produce nodal forces from
        // material stresses.
        IntegrateStressForElems(domain,
                                sigxx, sigyy, sigzz, determ, numElem,
                                domain.numNode());

        // check for negative element volume
        for (Index_t k = 0; k < numElem; ++k)
        {
            if (determ[k] <= Real_t(0.0))
            {
                CkAbort("Negative element volume detected");
            }
        }

        CalcHourglassControlForElems(domain, determ, hgcoef);

        Release(&determ);
        Release(&sigzz);
        Release(&sigyy);
        Release(&sigxx);
    }
}

/******************************************/

void CalcForceForNodes(Domain &domain)
{
    Index_t numNode = domain.numNode();

    // Initialize forces to zero
    for (Index_t i = 0; i < numNode; ++i)
    {
        domain.fx(i) = Real_t(0.0);
        domain.fy(i) = Real_t(0.0);
        domain.fz(i) = Real_t(0.0);
    }

    /* Calcforce calls partial, force, hourq */
    CalcVolumeForceForElems(domain);

    // In MPI version, boundary communication would happen here
    // In Charm++, this is handled by the communication infrastructure
}

/******************************************/

void CalcAccelerationForNodes(Domain &domain, Index_t numNode)
{
    for (Index_t i = 0; i < numNode; ++i)
    {
        domain.xdd(i) = domain.fx(i) / domain.nodalMass(i);
        domain.ydd(i) = domain.fy(i) / domain.nodalMass(i);
        domain.zdd(i) = domain.fz(i) / domain.nodalMass(i);
    }
}

/******************************************/

void ApplyAccelerationBoundaryConditionsForNodes(Domain &domain)
{
    Index_t size = domain.sizeX();
    Index_t numNodeBC = (size + 1) * (size + 1);

    if (!domain.symmXempty())
    {
        for (Index_t i = 0; i < numNodeBC; ++i)
            domain.xdd(domain.symmX(i)) = Real_t(0.0);
    }

    if (!domain.symmYempty())
    {
        for (Index_t i = 0; i < numNodeBC; ++i)
            domain.ydd(domain.symmY(i)) = Real_t(0.0);
    }

    if (!domain.symmZempty())
    {
        for (Index_t i = 0; i < numNodeBC; ++i)
            domain.zdd(domain.symmZ(i)) = Real_t(0.0);
    }
}

/******************************************/

void CalcVelocityForNodes(Domain &domain, const Real_t dt, const Real_t u_cut,
                          Index_t numNode)
{
    for (Index_t i = 0; i < numNode; ++i)
    {
        Real_t xdtmp, ydtmp, zdtmp;

        xdtmp = domain.xd(i) + domain.xdd(i) * dt;
        if (FABS(xdtmp) < u_cut)
            xdtmp = Real_t(0.0);
        domain.xd(i) = xdtmp;

        ydtmp = domain.yd(i) + domain.ydd(i) * dt;
        if (FABS(ydtmp) < u_cut)
            ydtmp = Real_t(0.0);
        domain.yd(i) = ydtmp;

        zdtmp = domain.zd(i) + domain.zdd(i) * dt;
        if (FABS(zdtmp) < u_cut)
            zdtmp = Real_t(0.0);
        domain.zd(i) = zdtmp;
    }
}

/******************************************/

void CalcPositionForNodes(Domain &domain, const Real_t dt, Index_t numNode)
{
    for (Index_t i = 0; i < numNode; ++i)
    {
        domain.x(i) += domain.xd(i) * dt;
        domain.y(i) += domain.yd(i) * dt;
        domain.z(i) += domain.zd(i) * dt;
    }
}

/******************************************/

Real_t CalcElemVolume(const Real_t x0, const Real_t x1,
                      const Real_t x2, const Real_t x3,
                      const Real_t x4, const Real_t x5,
                      const Real_t x6, const Real_t x7,
                      const Real_t y0, const Real_t y1,
                      const Real_t y2, const Real_t y3,
                      const Real_t y4, const Real_t y5,
                      const Real_t y6, const Real_t y7,
                      const Real_t z0, const Real_t z1,
                      const Real_t z2, const Real_t z3,
                      const Real_t z4, const Real_t z5,
                      const Real_t z6, const Real_t z7)
{
    Real_t twelveth = Real_t(1.0) / Real_t(12.0);

    Real_t dx61 = x6 - x1;
    Real_t dy61 = y6 - y1;
    Real_t dz61 = z6 - z1;

    Real_t dx70 = x7 - x0;
    Real_t dy70 = y7 - y0;
    Real_t dz70 = z7 - z0;

    Real_t dx63 = x6 - x3;
    Real_t dy63 = y6 - y3;
    Real_t dz63 = z6 - z3;

    Real_t dx20 = x2 - x0;
    Real_t dy20 = y2 - y0;
    Real_t dz20 = z2 - z0;

    Real_t dx50 = x5 - x0;
    Real_t dy50 = y5 - y0;
    Real_t dz50 = z5 - z0;

    Real_t dx64 = x6 - x4;
    Real_t dy64 = y6 - y4;
    Real_t dz64 = z6 - z4;

    Real_t dx31 = x3 - x1;
    Real_t dy31 = y3 - y1;
    Real_t dz31 = z3 - z1;

    Real_t dx72 = x7 - x2;
    Real_t dy72 = y7 - y2;
    Real_t dz72 = z7 - z2;

    Real_t dx43 = x4 - x3;
    Real_t dy43 = y4 - y3;
    Real_t dz43 = z4 - z3;

    Real_t dx57 = x5 - x7;
    Real_t dy57 = y5 - y7;
    Real_t dz57 = z5 - z7;

    Real_t dx14 = x1 - x4;
    Real_t dy14 = y1 - y4;
    Real_t dz14 = z1 - z4;

    Real_t dx25 = x2 - x5;
    Real_t dy25 = y2 - y5;
    Real_t dz25 = z2 - z5;

#define TRIPLE_PRODUCT(x1, y1, z1, x2, y2, z2, x3, y3, z3) \
    ((x1) * ((y2) * (z3) - (z2) * (y3)) + (x2) * ((z1) * (y3) - (y1) * (z3)) + (x3) * ((y1) * (z2) - (z1) * (y2)))

    Real_t volume =
        TRIPLE_PRODUCT(dx31 + dx72, dx63, dx20,
                       dy31 + dy72, dy63, dy20,
                       dz31 + dz72, dz63, dz20) +
        TRIPLE_PRODUCT(dx43 + dx57, dx64, dx70,
                       dy43 + dy57, dy64, dy70,
                       dz43 + dz57, dz64, dz70) +
        TRIPLE_PRODUCT(dx14 + dx25, dx61, dx50,
                       dy14 + dy25, dy61, dy50,
                       dz14 + dz25, dz61, dz50);

#undef TRIPLE_PRODUCT

    volume *= twelveth;

    return volume;
}

/******************************************/

Real_t CalcElemVolume(const Real_t x[8], const Real_t y[8], const Real_t z[8])
{
    return CalcElemVolume(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7],
                          y[0], y[1], y[2], y[3], y[4], y[5], y[6], y[7],
                          z[0], z[1], z[2], z[3], z[4], z[5], z[6], z[7]);
}

/******************************************/

void LagrangeElements(Domain &domain, Index_t numElem)
{
    CalcLagrangeElements(domain);

    /* Calculate Q.  (Monotonic q option requires communication) */
    CalcQForElems(domain);

    ApplyMaterialPropertiesForElems(domain);

    UpdateVolumesForElems(domain, domain.v_cut(), numElem);
}

/******************************************/

void CalcCourantConstraintForElems(Domain &domain, Index_t length,
                                   Index_t *regElemlist,
                                   Real_t qqc, Real_t &dtcourant)
{
    Real_t qqc2 = Real_t(64.0) * qqc * qqc;
    Real_t dtcourant_tmp = dtcourant;
    Index_t courant_elem = -1;

    for (Index_t i = 0; i < length; ++i)
    {
        Index_t indx = regElemlist[i];
        Real_t dtf = domain.ss(indx) * domain.ss(indx);

        if (domain.vdov(indx) < Real_t(0.))
        {
            dtf = dtf + qqc2 * domain.arealg(indx) * domain.arealg(indx) * domain.vdov(indx) * domain.vdov(indx);
        }

        dtf = SQRT(dtf);
        dtf = domain.arealg(indx) / dtf;

        if (domain.vdov(indx) != Real_t(0.))
        {
            if (dtf < dtcourant_tmp)
            {
                dtcourant_tmp = dtf;
                courant_elem = indx;
            }
        }
    }

    if (courant_elem != -1)
    {
        dtcourant = dtcourant_tmp;
    }
}

/******************************************/

void CalcHydroConstraintForElems(Domain &domain, Index_t length,
                                 Index_t *regElemlist, Real_t dvovmax, Real_t &dthydro)
{
    Real_t dthydro_tmp = dthydro;
    Index_t hydro_elem = -1;

    for (Index_t i = 0; i < length; ++i)
    {
        Index_t indx = regElemlist[i];

        if (domain.vdov(indx) != Real_t(0.))
        {
            Real_t dtdvov = dvovmax / (FABS(domain.vdov(indx)) + Real_t(1.e-20));

            if (dthydro_tmp > dtdvov)
            {
                dthydro_tmp = dtdvov;
                hydro_elem = indx;
            }
        }
    }

    if (hydro_elem != -1)
    {
        dthydro = dthydro_tmp;
    }
}

/******************************************/

// Include exact MPI physics implementations
#include "lulesh-mpi-physics.C"

void CalcLagrangeElements(Domain &domain)
{
    Index_t numElem = domain.numElem();
    if (numElem > 0)
    {
        const Real_t deltatime = domain.deltatime();

        domain.AllocateStrains(numElem);

        CalcKinematicsForElems(domain, deltatime, numElem);

        // element loop to do some stuff not included in the elemlib function.
        for (Index_t k = 0; k < numElem; ++k)
        {
            // calc strain rate and apply as constraint (only done in FB element)
            Real_t vdov = domain.dxx(k) + domain.dyy(k) + domain.dzz(k);
            Real_t vdovthird = vdov / Real_t(3.0);

            // make the rate of deformation tensor deviatoric
            domain.vdov(k) = vdov;
            domain.dxx(k) -= vdovthird;
            domain.dyy(k) -= vdovthird;
            domain.dzz(k) -= vdovthird;

            // See if any volumes are negative, and take appropriate action.
            if (domain.vnew(k) <= Real_t(0.0))
            {
                CkAbort("Negative element volume detected");
            }
        }
        domain.DeallocateStrains();
    }
}

// Exact MPI implementation adapted for Charm++ (single processor)
static inline void CalcMonotonicQGradientsForElems(Domain &domain)
{
    Index_t numElem = domain.numElem();

    for (Index_t i = 0; i < numElem; ++i)
    {
        const Real_t ptiny = Real_t(1.e-36);
        Real_t ax, ay, az;
        Real_t dxv, dyv, dzv;

        const Index_t *elemToNode = domain.nodelist(i);
        Index_t n0 = elemToNode[0];
        Index_t n1 = elemToNode[1];
        Index_t n2 = elemToNode[2];
        Index_t n3 = elemToNode[3];
        Index_t n4 = elemToNode[4];
        Index_t n5 = elemToNode[5];
        Index_t n6 = elemToNode[6];
        Index_t n7 = elemToNode[7];

        Real_t x0 = domain.x(n0);
        Real_t x1 = domain.x(n1);
        Real_t x2 = domain.x(n2);
        Real_t x3 = domain.x(n3);
        Real_t x4 = domain.x(n4);
        Real_t x5 = domain.x(n5);
        Real_t x6 = domain.x(n6);
        Real_t x7 = domain.x(n7);
        Real_t y0 = domain.y(n0);
        Real_t y1 = domain.y(n1);
        Real_t y2 = domain.y(n2);
        Real_t y3 = domain.y(n3);
        Real_t y4 = domain.y(n4);
        Real_t y5 = domain.y(n5);
        Real_t y6 = domain.y(n6);
        Real_t y7 = domain.y(n7);
        Real_t z0 = domain.z(n0);
        Real_t z1 = domain.z(n1);
        Real_t z2 = domain.z(n2);
        Real_t z3 = domain.z(n3);
        Real_t z4 = domain.z(n4);
        Real_t z5 = domain.z(n5);
        Real_t z6 = domain.z(n6);
        Real_t z7 = domain.z(n7);

        Real_t xv0 = domain.xd(n0);
        Real_t xv1 = domain.xd(n1);
        Real_t xv2 = domain.xd(n2);
        Real_t xv3 = domain.xd(n3);
        Real_t xv4 = domain.xd(n4);
        Real_t xv5 = domain.xd(n5);
        Real_t xv6 = domain.xd(n6);
        Real_t xv7 = domain.xd(n7);
        Real_t yv0 = domain.yd(n0);
        Real_t yv1 = domain.yd(n1);
        Real_t yv2 = domain.yd(n2);
        Real_t yv3 = domain.yd(n3);
        Real_t yv4 = domain.yd(n4);
        Real_t yv5 = domain.yd(n5);
        Real_t yv6 = domain.yd(n6);
        Real_t yv7 = domain.yd(n7);
        Real_t zv0 = domain.zd(n0);
        Real_t zv1 = domain.zd(n1);
        Real_t zv2 = domain.zd(n2);
        Real_t zv3 = domain.zd(n3);
        Real_t zv4 = domain.zd(n4);
        Real_t zv5 = domain.zd(n5);
        Real_t zv6 = domain.zd(n6);
        Real_t zv7 = domain.zd(n7);

        Real_t vol = domain.volo(i) * domain.vnew(i);
        Real_t norm = Real_t(1.0) / (vol + ptiny);

        Real_t dxj = Real_t(-0.25) * ((x0 + x1 + x5 + x4) - (x3 + x2 + x6 + x7));
        Real_t dyj = Real_t(-0.25) * ((y0 + y1 + y5 + y4) - (y3 + y2 + y6 + y7));
        Real_t dzj = Real_t(-0.25) * ((z0 + z1 + z5 + z4) - (z3 + z2 + z6 + z7));

        Real_t dxi = Real_t(0.25) * ((x1 + x2 + x6 + x5) - (x0 + x3 + x7 + x4));
        Real_t dyi = Real_t(0.25) * ((y1 + y2 + y6 + y5) - (y0 + y3 + y7 + y4));
        Real_t dzi = Real_t(0.25) * ((z1 + z2 + z6 + z5) - (z0 + z3 + z7 + z4));

        Real_t dxk = Real_t(0.25) * ((x4 + x5 + x6 + x7) - (x0 + x1 + x2 + x3));
        Real_t dyk = Real_t(0.25) * ((y4 + y5 + y6 + y7) - (y0 + y1 + y2 + y3));
        Real_t dzk = Real_t(0.25) * ((z4 + z5 + z6 + z7) - (z0 + z1 + z2 + z3));

        /* find delvk and delxk ( i cross j ) */
        ax = dyi * dzj - dzi * dyj;
        ay = dzi * dxj - dxi * dzj;
        az = dxi * dyj - dyi * dxj;

        domain.delx_zeta(i) = vol / SQRT(ax * ax + ay * ay + az * az + ptiny);

        ax *= norm;
        ay *= norm;
        az *= norm;

        dxv = Real_t(0.25) * ((xv4 + xv5 + xv6 + xv7) - (xv0 + xv1 + xv2 + xv3));
        dyv = Real_t(0.25) * ((yv4 + yv5 + yv6 + yv7) - (yv0 + yv1 + yv2 + yv3));
        dzv = Real_t(0.25) * ((zv4 + zv5 + zv6 + zv7) - (zv0 + zv1 + zv2 + zv3));

        domain.delv_zeta(i) = ax * dxv + ay * dyv + az * dzv;

        /* find delxi and delvi ( j cross k ) */
        ax = dyj * dzk - dzj * dyk;
        ay = dzj * dxk - dxj * dzk;
        az = dxj * dyk - dyj * dxk;

        domain.delx_xi(i) = vol / SQRT(ax * ax + ay * ay + az * az + ptiny);

        ax *= norm;
        ay *= norm;
        az *= norm;

        dxv = Real_t(0.25) * ((xv1 + xv2 + xv6 + xv5) - (xv0 + xv3 + xv7 + xv4));
        dyv = Real_t(0.25) * ((yv1 + yv2 + yv6 + yv5) - (yv0 + yv3 + yv7 + yv4));
        dzv = Real_t(0.25) * ((zv1 + zv2 + zv6 + zv5) - (zv0 + zv3 + zv7 + zv4));

        domain.delv_xi(i) = ax * dxv + ay * dyv + az * dzv;

        /* find delxj and delvj ( k cross i ) */
        ax = dyk * dzi - dzk * dyi;
        ay = dzk * dxi - dxk * dzi;
        az = dxk * dyi - dyk * dxi;

        domain.delx_eta(i) = vol / SQRT(ax * ax + ay * ay + az * az + ptiny);

        ax *= norm;
        ay *= norm;
        az *= norm;

        dxv = Real_t(-0.25) * ((xv0 + xv1 + xv5 + xv4) - (xv3 + xv2 + xv6 + xv7));
        dyv = Real_t(-0.25) * ((yv0 + yv1 + yv5 + yv4) - (yv3 + yv2 + yv6 + yv7));
        dzv = Real_t(-0.25) * ((zv0 + zv1 + zv5 + zv4) - (zv3 + zv2 + zv6 + zv7));

        domain.delv_eta(i) = ax * dxv + ay * dyv + az * dzv;
    }
}

static inline void CalcMonotonicQRegionForElems(Domain &domain, Int_t r, Real_t ptiny)
{
    Real_t monoq_limiter_mult = domain.monoq_limiter_mult();
    Real_t monoq_max_slope = domain.monoq_max_slope();
    Real_t qlc_monoq = domain.qlc_monoq();
    Real_t qqc_monoq = domain.qqc_monoq();

    for (Index_t i = 0; i < domain.regElemSize(r); ++i)
    {
        Index_t ielem = domain.regElemlist(r, i);
        Real_t qlin, qquad;
        Real_t phixi, phieta, phizeta;
        Int_t bcMask = domain.elemBC(ielem);
        Real_t delvm = 0.0, delvp = 0.0;

        /*  phixi     */
        Real_t norm = Real_t(1.) / (domain.delv_xi(ielem) + ptiny);

        switch (bcMask & XI_M)
        {
        case XI_M_COMM: /* needs comm data */
        case 0:
            delvm = domain.delv_xi(domain.lxim(ielem));
            break;
        case XI_M_SYMM:
            delvm = domain.delv_xi(ielem);
            break;
        case XI_M_FREE:
            delvm = Real_t(0.0);
            break;
        default:
            delvm = 0;
            break;
        }
        switch (bcMask & XI_P)
        {
        case XI_P_COMM: /* needs comm data */
        case 0:
            delvp = domain.delv_xi(domain.lxip(ielem));
            break;
        case XI_P_SYMM:
            delvp = domain.delv_xi(ielem);
            break;
        case XI_P_FREE:
            delvp = Real_t(0.0);
            break;
        default:
            delvp = 0;
            break;
        }

        Real_t delvm_xi = delvm;
        Real_t delvp_xi = delvp;

        if (delvm_xi * delvp_xi > Real_t(0.))
        {
            Real_t rho = delvm_xi * delvp_xi;
            rho = (rho < Real_t(0.)) ? -rho : rho;
            phixi = Real_t(2.0) * rho / (delvm_xi + delvp_xi);
        }
        else
        {
            phixi = Real_t(0.);
        }

        /*  phieta     */
        norm = Real_t(1.) / (domain.delv_eta(ielem) + ptiny);

        switch (bcMask & ETA_M)
        {
        case ETA_M_COMM: /* needs comm data */
        case 0:
            delvm = domain.delv_eta(domain.letam(ielem));
            break;
        case ETA_M_SYMM:
            delvm = domain.delv_eta(ielem);
            break;
        case ETA_M_FREE:
            delvm = Real_t(0.0);
            break;
        default:
            delvm = 0;
            break;
        }
        switch (bcMask & ETA_P)
        {
        case ETA_P_COMM: /* needs comm data */
        case 0:
            delvp = domain.delv_eta(domain.letap(ielem));
            break;
        case ETA_P_SYMM:
            delvp = domain.delv_eta(ielem);
            break;
        case ETA_P_FREE:
            delvp = Real_t(0.0);
            break;
        default:
            delvp = 0;
            break;
        }

        Real_t delvm_eta = delvm;
        Real_t delvp_eta = delvp;

        if (delvm_eta * delvp_eta > Real_t(0.))
        {
            Real_t rho = delvm_eta * delvp_eta;
            rho = (rho < Real_t(0.)) ? -rho : rho;
            phieta = Real_t(2.0) * rho / (delvm_eta + delvp_eta);
        }
        else
        {
            phieta = Real_t(0.);
        }

        /*  phizeta     */
        norm = Real_t(1.) / (domain.delv_zeta(ielem) + ptiny);

        switch (bcMask & ZETA_M)
        {
        case ZETA_M_COMM: /* needs comm data */
        case 0:
            delvm = domain.delv_zeta(domain.lzetam(ielem));
            break;
        case ZETA_M_SYMM:
            delvm = domain.delv_zeta(ielem);
            break;
        case ZETA_M_FREE:
            delvm = Real_t(0.0);
            break;
        default:
            delvm = 0;
            break;
        }
        switch (bcMask & ZETA_P)
        {
        case ZETA_P_COMM: /* needs comm data */
        case 0:
            delvp = domain.delv_zeta(domain.lzetap(ielem));
            break;
        case ZETA_P_SYMM:
            delvp = domain.delv_zeta(ielem);
            break;
        case ZETA_P_FREE:
            delvp = Real_t(0.0);
            break;
        default:
            delvp = 0;
            break;
        }

        Real_t delvm_zeta = delvm;
        Real_t delvp_zeta = delvp;

        if (delvm_zeta * delvp_zeta > Real_t(0.))
        {
            Real_t rho = delvm_zeta * delvp_zeta;
            rho = (rho < Real_t(0.)) ? -rho : rho;
            phizeta = Real_t(2.0) * rho / (delvm_zeta + delvp_zeta);
        }
        else
        {
            phizeta = Real_t(0.);
        }

        /* Remove length scale */
        if (domain.vdov(ielem) > Real_t(0.))
        {
            qlin = Real_t(0.);
            qquad = Real_t(0.);
        }
        else
        {
            Real_t delvxxi = domain.delv_xi(ielem) * domain.delx_xi(ielem);
            Real_t delvxeta = domain.delv_eta(ielem) * domain.delx_eta(ielem);
            Real_t delvxzeta = domain.delv_zeta(ielem) * domain.delx_zeta(ielem);

            if (delvxxi > Real_t(0.))
                delvxxi = Real_t(0.);
            if (delvxeta > Real_t(0.))
                delvxeta = Real_t(0.);
            if (delvxzeta > Real_t(0.))
                delvxzeta = Real_t(0.);

            Real_t rho = domain.elemMass(ielem) / (domain.volo(ielem) * domain.vnew(ielem));

            qlin = -qlc_monoq * rho *
                   (delvxxi * (Real_t(1.) - phixi) +
                    delvxeta * (Real_t(1.) - phieta) +
                    delvxzeta * (Real_t(1.) - phizeta));

            qquad = qqc_monoq * rho *
                    (delvxxi * delvxxi * (Real_t(1.) - phixi * phixi) +
                     delvxeta * delvxeta * (Real_t(1.) - phieta * phieta) +
                     delvxzeta * delvxzeta * (Real_t(1.) - phizeta * phizeta));
        }

        domain.qq(ielem) = qquad;
        domain.ql(ielem) = qlin;
    }
}

static inline void CalcMonotonicQForElems(Domain &domain)
{
    const Real_t ptiny = Real_t(1.e-36);

    for (Index_t r = 0; r < domain.numReg(); ++r)
    {
        if (domain.regElemSize(r) > 0)
        {
            CalcMonotonicQRegionForElems(domain, r, ptiny);
        }
    }
}

void CalcQForElems(Domain &domain)
{
    //
    // MONOTONIC Q option - Exact MPI implementation
    //

    Index_t numElem = domain.numElem();

    if (numElem != 0)
    {
        // For single processor, we don't need ghost elements
        Int_t allElem = numElem;

        domain.AllocateGradients(numElem, allElem);

        /* Calculate velocity gradients */
        CalcMonotonicQGradientsForElems(domain);

        CalcMonotonicQForElems(domain);

        // Free up memory
        domain.DeallocateGradients();

        /* Don't allow excessive artificial viscosity */
        Index_t idx = -1;
        for (Index_t i = 0; i < numElem; ++i)
        {
            if (domain.q(i) > domain.qstop())
            {
                idx = i;
                break;
            }
        }

        if (idx >= 0)
        {
            CkAbort("Excessive artificial viscosity");
        }
    }
}

// Forward declarations for exact MPI EOS functions
static inline void CalcEnergyForElems(Real_t *p_new, Real_t *e_new, Real_t *q_new,
                                      Real_t *bvc, Real_t *pbvc,
                                      Real_t *p_old, Real_t *e_old, Real_t *q_old,
                                      Real_t *compression, Real_t *compHalfStep,
                                      Real_t *vnewc, Real_t *work, Real_t *delvc, Real_t pmin,
                                      Real_t p_cut, Real_t e_cut, Real_t q_cut, Real_t emin,
                                      Real_t *qq_old, Real_t *ql_old,
                                      Real_t rho0,
                                      Real_t eosvmax,
                                      Int_t length, Index_t *regElemList);

static inline void CalcPressureForElems(Real_t *p_new, Real_t *bvc,
                                        Real_t *pbvc, Real_t *e_old,
                                        Real_t *compression, Real_t *vnewc,
                                        Real_t pmin,
                                        Real_t p_cut, Real_t eosvmax,
                                        Int_t length, Index_t *regElemList);

static inline void CalcSoundSpeedForElems(Domain &domain,
                                          Real_t *vnewc, Real_t rho0, Real_t *enewc,
                                          Real_t *pnewc, Real_t *pbvc,
                                          Real_t *bvc, Real_t ss4o3,
                                          Int_t length, Index_t *regElemList);

static inline void EvalEOSForElems(Domain &domain, Real_t *vnewc,
                                   Int_t numElemReg, Index_t *regElemList, Int_t rep);

// Include the exact MPI EOS implementation
#include "lulesh-exact-eos.C"

void UpdateVolumesForElems(Domain &domain, double v_cut, int numElem)
{
    // Update volumes from vnew (calculated in CalcLagrangeElements)
    for (Index_t i = 0; i < numElem; ++i)
    {
        Real_t tmpV = domain.vnew(i);

        // Apply volume cut-off
        if (FABS(tmpV - Real_t(1.0)) < v_cut)
        {
            tmpV = Real_t(1.0);
        }

        // Update the volume
        domain.v(i) = tmpV;
    }
}

/******************************************/

static inline void CalcElemFBHourglassForce(Real_t *xd, Real_t *yd, Real_t *zd, Real_t hourgam[][4],
                                            Real_t coefficient,
                                            Real_t *hgfx, Real_t *hgfy, Real_t *hgfz)
{
    Real_t hxx[4];
    for (Index_t i = 0; i < 4; i++)
    {
        hxx[i] = hourgam[0][i] * xd[0] + hourgam[1][i] * xd[1] +
                 hourgam[2][i] * xd[2] + hourgam[3][i] * xd[3] +
                 hourgam[4][i] * xd[4] + hourgam[5][i] * xd[5] +
                 hourgam[6][i] * xd[6] + hourgam[7][i] * xd[7];
    }
    for (Index_t i = 0; i < 8; i++)
    {
        hgfx[i] = coefficient *
                  (hourgam[i][0] * hxx[0] + hourgam[i][1] * hxx[1] +
                   hourgam[i][2] * hxx[2] + hourgam[i][3] * hxx[3]);
    }
    for (Index_t i = 0; i < 4; i++)
    {
        hxx[i] = hourgam[0][i] * yd[0] + hourgam[1][i] * yd[1] +
                 hourgam[2][i] * yd[2] + hourgam[3][i] * yd[3] +
                 hourgam[4][i] * yd[4] + hourgam[5][i] * yd[5] +
                 hourgam[6][i] * yd[6] + hourgam[7][i] * yd[7];
    }
    for (Index_t i = 0; i < 8; i++)
    {
        hgfy[i] = coefficient *
                  (hourgam[i][0] * hxx[0] + hourgam[i][1] * hxx[1] +
                   hourgam[i][2] * hxx[2] + hourgam[i][3] * hxx[3]);
    }
    for (Index_t i = 0; i < 4; i++)
    {
        hxx[i] = hourgam[0][i] * zd[0] + hourgam[1][i] * zd[1] +
                 hourgam[2][i] * zd[2] + hourgam[3][i] * zd[3] +
                 hourgam[4][i] * zd[4] + hourgam[5][i] * zd[5] +
                 hourgam[6][i] * zd[6] + hourgam[7][i] * zd[7];
    }
    for (Index_t i = 0; i < 8; i++)
    {
        hgfz[i] = coefficient *
                  (hourgam[i][0] * hxx[0] + hourgam[i][1] * hxx[1] +
                   hourgam[i][2] * hxx[2] + hourgam[i][3] * hxx[3]);
    }
}
