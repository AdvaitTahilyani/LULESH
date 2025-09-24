#include "lulesh.h"

static inline void CalcFBHourglassForceForElems(Domain &domain,
                                                Real_t *determ,
                                                Real_t *x8n, Real_t *y8n, Real_t *z8n,
                                                Real_t *dvdx, Real_t *dvdy, Real_t *dvdz,
                                                Real_t hourg, Index_t numElem,
                                                Index_t numNode);

static inline void CalcElemFBHourglassForce(Real_t *xd, Real_t *yd, Real_t *zd, Real_t hourgam[][4],
                                            Real_t coefficient,
                                            Real_t *hgfx, Real_t *hgfy, Real_t *hgfz);

// Forward declarations for functions defined in lulesh-mpi-physics.C
void CollectDomainNodesToElemNodes(Domain &domain,
                                   const Index_t *elemToNode,
                                   Real_t elemX[8],
                                   Real_t elemY[8],
                                   Real_t elemZ[8]);

void CalcElemVolumeDerivative(Real_t *const pfx,
                              Real_t *const pfy,
                              Real_t *const pfz,
                              const Real_t *const x,
                              const Real_t *const y,
                              const Real_t *const z);

/******************************************/

void CalcHourglassControlForElems(Domain &domain,
                                  Real_t determ[], Real_t hgcoef)
{
    Index_t numElem = domain.numElem();
    Index_t numElem8 = numElem * 8;
    Real_t *dvdx = Allocate<Real_t>(numElem8);
    Real_t *dvdy = Allocate<Real_t>(numElem8);
    Real_t *dvdz = Allocate<Real_t>(numElem8);
    Real_t *x8n = Allocate<Real_t>(numElem8);
    Real_t *y8n = Allocate<Real_t>(numElem8);
    Real_t *z8n = Allocate<Real_t>(numElem8);

    /* start loop over elements */
    for (Index_t i = 0; i < numElem; ++i)
    {
        Real_t x1[8], y1[8], z1[8];
        Real_t pfx[8], pfy[8], pfz[8];

        Index_t *elemToNode = domain.nodelist(i);
        CollectDomainNodesToElemNodes(domain, elemToNode, x1, y1, z1);

        CalcElemVolumeDerivative(pfx, pfy, pfz, x1, y1, z1);

        /* load into temporary storage for FB Hour Glass control */
        for (Index_t ii = 0; ii < 8; ++ii)
        {
            Index_t jj = 8 * i + ii;

            dvdx[jj] = pfx[ii];
            dvdy[jj] = pfy[ii];
            dvdz[jj] = pfz[ii];
            x8n[jj] = x1[ii];
            y8n[jj] = y1[ii];
            z8n[jj] = z1[ii];
        }

        determ[i] = domain.volo(i) * domain.v(i);

        /* Do a check for negative volumes */
        if (domain.v(i) <= Real_t(0.0))
        {
            CkAbort("Negative volume detected in hourglass control");
        }
    }

    if (hgcoef > Real_t(0.))
    {
        CalcFBHourglassForceForElems(domain,
                                     determ, x8n, y8n, z8n, dvdx, dvdy, dvdz,
                                     hgcoef, numElem, domain.numNode());
    }

    Release(&z8n);
    Release(&y8n);
    Release(&x8n);
    Release(&dvdz);
    Release(&dvdy);
    Release(&dvdx);

    return;
}

/******************************************/

static inline void CalcFBHourglassForceForElems(Domain &domain,
                                                Real_t *determ,
                                                Real_t *x8n, Real_t *y8n, Real_t *z8n,
                                                Real_t *dvdx, Real_t *dvdy, Real_t *dvdz,
                                                Real_t hourg, Index_t numElem,
                                                Index_t numNode)
{
    /*************************************************
     *
     *     FUNCTION: Calculates the Flanagan-Belytschko anti-hourglass
     *               force.
     *
     *************************************************/

    Index_t numElem8 = numElem * 8;

    Real_t gamma[4][8];

    gamma[0][0] = Real_t(1.);
    gamma[0][1] = Real_t(1.);
    gamma[0][2] = Real_t(-1.);
    gamma[0][3] = Real_t(-1.);
    gamma[0][4] = Real_t(-1.);
    gamma[0][5] = Real_t(-1.);
    gamma[0][6] = Real_t(1.);
    gamma[0][7] = Real_t(1.);
    gamma[1][0] = Real_t(1.);
    gamma[1][1] = Real_t(-1.);
    gamma[1][2] = Real_t(-1.);
    gamma[1][3] = Real_t(1.);
    gamma[1][4] = Real_t(-1.);
    gamma[1][5] = Real_t(1.);
    gamma[1][6] = Real_t(1.);
    gamma[1][7] = Real_t(-1.);
    gamma[2][0] = Real_t(1.);
    gamma[2][1] = Real_t(-1.);
    gamma[2][2] = Real_t(1.);
    gamma[2][3] = Real_t(-1.);
    gamma[2][4] = Real_t(1.);
    gamma[2][5] = Real_t(-1.);
    gamma[2][6] = Real_t(1.);
    gamma[2][7] = Real_t(-1.);
    gamma[3][0] = Real_t(-1.);
    gamma[3][1] = Real_t(1.);
    gamma[3][2] = Real_t(-1.);
    gamma[3][3] = Real_t(1.);
    gamma[3][4] = Real_t(1.);
    gamma[3][5] = Real_t(-1.);
    gamma[3][6] = Real_t(1.);
    gamma[3][7] = Real_t(-1.);

    /*************************************************/
    /*    compute the hourglass modes */

    for (Index_t i2 = 0; i2 < numElem; ++i2)
    {
        Real_t hgfx[8], hgfy[8], hgfz[8];

        Real_t coefficient;

        Real_t hourgam[8][4];
        Real_t xd1[8], yd1[8], zd1[8];

        const Index_t *elemToNode = domain.nodelist(i2);
        Index_t i3 = 8 * i2;
        Real_t volinv = Real_t(1.0) / determ[i2];
        Real_t ss1, mass1, volume13;
        for (Index_t i1 = 0; i1 < 4; ++i1)
        {

            Real_t hourmodx =
                x8n[i3] * gamma[i1][0] + x8n[i3 + 1] * gamma[i1][1] +
                x8n[i3 + 2] * gamma[i1][2] + x8n[i3 + 3] * gamma[i1][3] +
                x8n[i3 + 4] * gamma[i1][4] + x8n[i3 + 5] * gamma[i1][5] +
                x8n[i3 + 6] * gamma[i1][6] + x8n[i3 + 7] * gamma[i1][7];

            Real_t hourmody =
                y8n[i3] * gamma[i1][0] + y8n[i3 + 1] * gamma[i1][1] +
                y8n[i3 + 2] * gamma[i1][2] + y8n[i3 + 3] * gamma[i1][3] +
                y8n[i3 + 4] * gamma[i1][4] + y8n[i3 + 5] * gamma[i1][5] +
                y8n[i3 + 6] * gamma[i1][6] + y8n[i3 + 7] * gamma[i1][7];

            Real_t hourmodz =
                z8n[i3] * gamma[i1][0] + z8n[i3 + 1] * gamma[i1][1] +
                z8n[i3 + 2] * gamma[i1][2] + z8n[i3 + 3] * gamma[i1][3] +
                z8n[i3 + 4] * gamma[i1][4] + z8n[i3 + 5] * gamma[i1][5] +
                z8n[i3 + 6] * gamma[i1][6] + z8n[i3 + 7] * gamma[i1][7];

            hourgam[0][i1] = gamma[i1][0] - volinv * (dvdx[i3] * hourmodx +
                                                      dvdy[i3] * hourmody +
                                                      dvdz[i3] * hourmodz);

            hourgam[1][i1] = gamma[i1][1] - volinv * (dvdx[i3 + 1] * hourmodx +
                                                      dvdy[i3 + 1] * hourmody +
                                                      dvdz[i3 + 1] * hourmodz);

            hourgam[2][i1] = gamma[i1][2] - volinv * (dvdx[i3 + 2] * hourmodx +
                                                      dvdy[i3 + 2] * hourmody +
                                                      dvdz[i3 + 2] * hourmodz);

            hourgam[3][i1] = gamma[i1][3] - volinv * (dvdx[i3 + 3] * hourmodx +
                                                      dvdy[i3 + 3] * hourmody +
                                                      dvdz[i3 + 3] * hourmodz);

            hourgam[4][i1] = gamma[i1][4] - volinv * (dvdx[i3 + 4] * hourmodx +
                                                      dvdy[i3 + 4] * hourmody +
                                                      dvdz[i3 + 4] * hourmodz);

            hourgam[5][i1] = gamma[i1][5] - volinv * (dvdx[i3 + 5] * hourmodx +
                                                      dvdy[i3 + 5] * hourmody +
                                                      dvdz[i3 + 5] * hourmodz);

            hourgam[6][i1] = gamma[i1][6] - volinv * (dvdx[i3 + 6] * hourmodx +
                                                      dvdy[i3 + 6] * hourmody +
                                                      dvdz[i3 + 6] * hourmodz);

            hourgam[7][i1] = gamma[i1][7] - volinv * (dvdx[i3 + 7] * hourmodx +
                                                      dvdy[i3 + 7] * hourmody +
                                                      dvdz[i3 + 7] * hourmodz);
        }

        /* compute forces */
        /* store forces into h arrays (force arrays) */

        ss1 = domain.ss(i2);
        mass1 = domain.elemMass(i2);
        volume13 = CBRT(determ[i2]);

        Index_t n0si2 = elemToNode[0];
        Index_t n1si2 = elemToNode[1];
        Index_t n2si2 = elemToNode[2];
        Index_t n3si2 = elemToNode[3];
        Index_t n4si2 = elemToNode[4];
        Index_t n5si2 = elemToNode[5];
        Index_t n6si2 = elemToNode[6];
        Index_t n7si2 = elemToNode[7];

        xd1[0] = domain.xd(n0si2);
        xd1[1] = domain.xd(n1si2);
        xd1[2] = domain.xd(n2si2);
        xd1[3] = domain.xd(n3si2);
        xd1[4] = domain.xd(n4si2);
        xd1[5] = domain.xd(n5si2);
        xd1[6] = domain.xd(n6si2);
        xd1[7] = domain.xd(n7si2);

        yd1[0] = domain.yd(n0si2);
        yd1[1] = domain.yd(n1si2);
        yd1[2] = domain.yd(n2si2);
        yd1[3] = domain.yd(n3si2);
        yd1[4] = domain.yd(n4si2);
        yd1[5] = domain.yd(n5si2);
        yd1[6] = domain.yd(n6si2);
        yd1[7] = domain.yd(n7si2);

        zd1[0] = domain.zd(n0si2);
        zd1[1] = domain.zd(n1si2);
        zd1[2] = domain.zd(n2si2);
        zd1[3] = domain.zd(n3si2);
        zd1[4] = domain.zd(n4si2);
        zd1[5] = domain.zd(n5si2);
        zd1[6] = domain.zd(n6si2);
        zd1[7] = domain.zd(n7si2);

        coefficient = -hourg * Real_t(0.01) * ss1 * mass1 / volume13;

        CalcElemFBHourglassForce(xd1, yd1, zd1,
                                 hourgam,
                                 coefficient, hgfx, hgfy, hgfz);

        // Add hourglass forces to nodal forces
        domain.fx(n0si2) += hgfx[0];
        domain.fy(n0si2) += hgfy[0];
        domain.fz(n0si2) += hgfz[0];

        domain.fx(n1si2) += hgfx[1];
        domain.fy(n1si2) += hgfy[1];
        domain.fz(n1si2) += hgfz[1];

        domain.fx(n2si2) += hgfx[2];
        domain.fy(n2si2) += hgfy[2];
        domain.fz(n2si2) += hgfz[2];

        domain.fx(n3si2) += hgfx[3];
        domain.fy(n3si2) += hgfy[3];
        domain.fz(n3si2) += hgfz[3];

        domain.fx(n4si2) += hgfx[4];
        domain.fy(n4si2) += hgfy[4];
        domain.fz(n4si2) += hgfz[4];

        domain.fx(n5si2) += hgfx[5];
        domain.fy(n5si2) += hgfy[5];
        domain.fz(n5si2) += hgfz[5];

        domain.fx(n6si2) += hgfx[6];
        domain.fy(n6si2) += hgfy[6];
        domain.fz(n6si2) += hgfz[6];

        domain.fx(n7si2) += hgfx[7];
        domain.fy(n7si2) += hgfy[7];
        domain.fz(n7si2) += hgfz[7];
    }

    return;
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
