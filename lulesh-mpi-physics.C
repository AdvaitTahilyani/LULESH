// Complete MPI physics implementations copied exactly from LULESH 2.0 MPI version
// This file contains the exact physics calculations to ensure identical results

#include "lulesh.h"

// Forward declaration for function defined in lulesh-compute.C
void CalcElemShapeFunctionDerivatives(Real_t const x[],
                                      Real_t const y[],
                                      Real_t const z[],
                                      Real_t b[][8],
                                      Real_t *const volume);

static inline Real_t AreaFace(const Real_t x0, const Real_t x1,
                              const Real_t x2, const Real_t x3,
                              const Real_t y0, const Real_t y1,
                              const Real_t y2, const Real_t y3,
                              const Real_t z0, const Real_t z1,
                              const Real_t z2, const Real_t z3)
{
  Real_t fx = (x2 - x0) - (x3 - x1);
  Real_t fy = (y2 - y0) - (y3 - y1);
  Real_t fz = (z2 - z0) - (z3 - z1);
  Real_t gx = (x2 - x0) + (x3 - x1);
  Real_t gy = (y2 - y0) + (y3 - y1);
  Real_t gz = (z2 - z0) + (z3 - z1);
  Real_t area =
      (fx * fx + fy * fy + fz * fz) *
          (gx * gx + gy * gy + gz * gz) -
      (fx * gx + fy * gy + fz * gz) *
          (fx * gx + fy * gy + fz * gz);
  return area;
}

static inline Real_t CalcElemCharacteristicLength(const Real_t x[8],
                                                  const Real_t y[8],
                                                  const Real_t z[8],
                                                  const Real_t volume)
{
  Real_t a, charLength = Real_t(0.0);

  a = AreaFace(x[0], x[1], x[2], x[3],
               y[0], y[1], y[2], y[3],
               z[0], z[1], z[2], z[3]);
  charLength = std::max(a, charLength);

  a = AreaFace(x[4], x[5], x[6], x[7],
               y[4], y[5], y[6], y[7],
               z[4], z[5], z[6], z[7]);
  charLength = std::max(a, charLength);

  a = AreaFace(x[0], x[1], x[5], x[4],
               y[0], y[1], y[5], y[4],
               z[0], z[1], z[5], z[4]);
  charLength = std::max(a, charLength);

  a = AreaFace(x[1], x[2], x[6], x[5],
               y[1], y[2], y[6], y[5],
               z[1], z[2], z[6], z[5]);
  charLength = std::max(a, charLength);

  a = AreaFace(x[2], x[3], x[7], x[6],
               y[2], y[3], y[7], y[6],
               z[2], z[3], z[7], z[6]);
  charLength = std::max(a, charLength);

  a = AreaFace(x[3], x[0], x[4], x[7],
               y[3], y[0], y[4], y[7],
               z[3], z[0], z[4], z[7]);
  charLength = std::max(a, charLength);

  charLength = Real_t(4.0) * volume / SQRT(charLength);

  return charLength;
}

// Helper functions already defined in lulesh-compute.C - using exact MPI implementations

static inline void CalcElemVelocityGradient(const Real_t *const xvel,
                                            const Real_t *const yvel,
                                            const Real_t *const zvel,
                                            const Real_t b[][8],
                                            const Real_t detJ,
                                            Real_t *const d)
{
  const Real_t inv_detJ = Real_t(1.0) / detJ;
  Real_t dyddx, dxddy, dzddx, dxddz, dzddy, dyddz;
  const Real_t *const pfx = b[0];
  const Real_t *const pfy = b[1];
  const Real_t *const pfz = b[2];

  d[0] = inv_detJ * (pfx[0] * (xvel[0] - xvel[6]) + pfx[1] * (xvel[1] - xvel[7]) + pfx[2] * (xvel[2] - xvel[4]) + pfx[3] * (xvel[3] - xvel[5]));

  d[1] = inv_detJ * (pfy[0] * (yvel[0] - yvel[6]) + pfy[1] * (yvel[1] - yvel[7]) + pfy[2] * (yvel[2] - yvel[4]) + pfy[3] * (yvel[3] - yvel[5]));

  d[2] = inv_detJ * (pfz[0] * (zvel[0] - zvel[6]) + pfz[1] * (zvel[1] - zvel[7]) + pfz[2] * (zvel[2] - zvel[4]) + pfz[3] * (zvel[3] - zvel[5]));

  dyddx = inv_detJ * (pfx[0] * (yvel[0] - yvel[6]) + pfx[1] * (yvel[1] - yvel[7]) + pfx[2] * (yvel[2] - yvel[4]) + pfx[3] * (yvel[3] - yvel[5]));

  dxddy = inv_detJ * (pfy[0] * (xvel[0] - xvel[6]) + pfy[1] * (xvel[1] - xvel[7]) + pfy[2] * (xvel[2] - xvel[4]) + pfy[3] * (xvel[3] - xvel[5]));

  dzddx = inv_detJ * (pfx[0] * (zvel[0] - zvel[6]) + pfx[1] * (zvel[1] - zvel[7]) + pfx[2] * (zvel[2] - zvel[4]) + pfx[3] * (zvel[3] - zvel[5]));

  dxddz = inv_detJ * (pfz[0] * (xvel[0] - xvel[6]) + pfz[1] * (xvel[1] - xvel[7]) + pfz[2] * (xvel[2] - xvel[4]) + pfz[3] * (xvel[3] - xvel[5]));

  dzddy = inv_detJ * (pfy[0] * (zvel[0] - zvel[6]) + pfy[1] * (zvel[1] - zvel[7]) + pfy[2] * (zvel[2] - zvel[4]) + pfy[3] * (zvel[3] - zvel[5]));

  dyddz = inv_detJ * (pfz[0] * (yvel[0] - yvel[6]) + pfz[1] * (yvel[1] - yvel[7]) + pfz[2] * (yvel[2] - yvel[4]) + pfz[3] * (yvel[3] - yvel[5]));
  d[5] = Real_t(.5) * (dxddy + dyddx);
  d[4] = Real_t(.5) * (dxddz + dzddx);
  d[3] = Real_t(.5) * (dzddy + dyddz);
}

void CalcKinematicsForElems(Domain &domain, Real_t deltaTime, Index_t numElem)
{
  // loop over all elements
  for (Index_t k = 0; k < numElem; ++k)
  {
    Real_t B[3][8]; /** shape function derivatives */
    Real_t D[6];
    Real_t x_local[8];
    Real_t y_local[8];
    Real_t z_local[8];
    Real_t xd_local[8];
    Real_t yd_local[8];
    Real_t zd_local[8];
    Real_t detJ = Real_t(0.0);

    Real_t volume;
    Real_t relativeVolume;
    const Index_t *const elemToNode = domain.nodelist(k);

    // get nodal coordinates from global arrays and copy into local arrays.
    for (Index_t lnode = 0; lnode < 8; ++lnode)
    {
<<<<<<< Updated upstream
        Real_t B[3][8]; /** shape function derivatives */
        Real_t D[6];
        Real_t x_local[8];
        Real_t y_local[8];
        Real_t z_local[8];
        Real_t xd_local[8];
        Real_t yd_local[8];
        Real_t zd_local[8];
        Real_t detJ = Real_t(0.0);

        Real_t volume;
        Real_t relativeVolume;
        const Index_t *const elemToNode = domain.nodelist(k);

        // get nodal coordinates from global arrays and copy into local arrays.
        for (Index_t lnode = 0; lnode < 8; ++lnode)
        {
            Index_t gnode = elemToNode[lnode];
            x_local[lnode] = domain.x(gnode);
            y_local[lnode] = domain.y(gnode);
            z_local[lnode] = domain.z(gnode);
        }

        // volume calculations
        volume = CalcElemVolume(x_local, y_local, z_local);
        relativeVolume = volume / domain.volo(k);
        domain.vnew(k) = relativeVolume;
        domain.delv(k) = relativeVolume - domain.v(k);

        // set characteristic length using exact MPI calculation
        Real_t charLength = CalcElemCharacteristicLength(x_local, y_local, z_local, volume);
        domain.arealg(k) = charLength;

        // get nodal velocities from global array and copy into local arrays.
        for (Index_t lnode = 0; lnode < 8; ++lnode)
        {
            Index_t gnode = elemToNode[lnode];
            xd_local[lnode] = domain.xd(gnode);
            yd_local[lnode] = domain.yd(gnode);
            zd_local[lnode] = domain.zd(gnode);
        }

        Real_t dt2 = Real_t(0.5) * deltaTime;

        // Debug prints removed for clean output

        for (Index_t j = 0; j < 8; ++j)
        {
            x_local[j] -= dt2 * xd_local[j];
            y_local[j] -= dt2 * yd_local[j];
            z_local[j] -= dt2 * zd_local[j];
        }

        CalcElemShapeFunctionDerivatives(x_local, y_local, z_local,
                                         B, &detJ);

        CalcElemVelocityGradient(xd_local, yd_local, zd_local,
                                 B, detJ, D);

        // put velocity gradient quantities into their global arrays.
        domain.dxx(k) = D[0];
        domain.dyy(k) = D[1];
        domain.dzz(k) = D[2];
=======
      Index_t gnode = elemToNode[lnode];
      x_local[lnode] = domain.x(gnode);
      y_local[lnode] = domain.y(gnode);
      z_local[lnode] = domain.z(gnode);
>>>>>>> Stashed changes
    }

    // volume calculations
    volume = CalcElemVolume(x_local, y_local, z_local);
    relativeVolume = volume / domain.volo(k);
    domain.vnew(k) = relativeVolume;
    domain.delv(k) = relativeVolume - domain.v(k);

    // DEBUG: Print volume calculation details for element 0
    // if (k == 0) {
    //     CkPrintf("DEBUG CalcKinematicsForElems elem0: volume=%.6e, volo=%.6e, v=%.6e, vnew=%.6e, delv=%.6e\n",
    //              volume, domain.volo(k), domain.v(k), domain.vnew(k), domain.delv(k));
    //     CkPrintf("DEBUG elem0 coords: x=(%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f)\n",
    //              x_local[0], x_local[1], x_local[2], x_local[3], x_local[4], x_local[5], x_local[6], x_local[7]);
    //     CkPrintf("DEBUG elem0 coords: y=(%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f)\n",
    //              y_local[0], y_local[1], y_local[2], y_local[3], y_local[4], y_local[5], y_local[6], y_local[7]);
    //     CkPrintf("DEBUG elem0 coords: z=(%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f)\n",
    //              z_local[0], z_local[1], z_local[2], z_local[3], z_local[4], z_local[5], z_local[6], z_local[7]);
    // }

    // set characteristic length using exact MPI calculation
    Real_t charLength = CalcElemCharacteristicLength(x_local, y_local, z_local, volume);
    domain.arealg(k) = charLength;

    // get nodal velocities from global array and copy into local arrays.
    for (Index_t lnode = 0; lnode < 8; ++lnode)
    {
      Index_t gnode = elemToNode[lnode];
      xd_local[lnode] = domain.xd(gnode);
      yd_local[lnode] = domain.yd(gnode);
      zd_local[lnode] = domain.zd(gnode);
    }

    Real_t dt2 = Real_t(0.5) * deltaTime;

    // DEBUG: Print velocities for element 0
    // if (k == 0) {
    //     CkPrintf("DEBUG elem0 velocities: xd=(%.6e,%.6e,%.6e,%.6e,%.6e,%.6e,%.6e,%.6e)\n",
    //              xd_local[0], xd_local[1], xd_local[2], xd_local[3], xd_local[4], xd_local[5], xd_local[6], xd_local[7]);
    //     CkPrintf("DEBUG elem0 velocities: yd=(%.6e,%.6e,%.6e,%.6e,%.6e,%.6e,%.6e,%.6e)\n",
    //              yd_local[0], yd_local[1], yd_local[2], yd_local[3], yd_local[4], yd_local[5], yd_local[6], yd_local[7]);
    //     CkPrintf("DEBUG elem0 velocities: zd=(%.6e,%.6e,%.6e,%.6e,%.6e,%.6e,%.6e,%.6e)\n",
    //              zd_local[0], zd_local[1], zd_local[2], zd_local[3], zd_local[4], zd_local[5], zd_local[6], zd_local[7]);
    // }

    for (Index_t j = 0; j < 8; ++j)
    {
      x_local[j] -= dt2 * xd_local[j];
      y_local[j] -= dt2 * yd_local[j];
      z_local[j] -= dt2 * zd_local[j];
    }

    CalcElemShapeFunctionDerivatives(x_local, y_local, z_local,
                                     B, &detJ);

    CalcElemVelocityGradient(xd_local, yd_local, zd_local,
                             B, detJ, D);

    // put velocity gradient quantities into their global arrays.
    domain.dxx(k) = D[0];
    domain.dyy(k) = D[1];
    domain.dzz(k) = D[2];
  }
}

/******************************************/

static inline void VoluDer(const Real_t x0, const Real_t x1, const Real_t x2,
                           const Real_t x3, const Real_t x4, const Real_t x5,
                           const Real_t y0, const Real_t y1, const Real_t y2,
                           const Real_t y3, const Real_t y4, const Real_t y5,
                           const Real_t z0, const Real_t z1, const Real_t z2,
                           const Real_t z3, const Real_t z4, const Real_t z5,
                           Real_t *dvdx, Real_t *dvdy, Real_t *dvdz)
{
  const Real_t twelfth = Real_t(1.0) / Real_t(12.0);

  *dvdx =
      (y1 + y2) * (z0 + z1) - (y0 + y1) * (z1 + z2) +
      (y0 + y4) * (z3 + z4) - (y3 + y4) * (z0 + z4) -
      (y2 + y5) * (z3 + z5) + (y3 + y5) * (z2 + z5);
  *dvdy =
      -(x1 + x2) * (z0 + z1) + (x0 + x1) * (z1 + z2) -
      (x0 + x4) * (z3 + z4) + (x3 + x4) * (z0 + z4) +
      (x2 + x5) * (z3 + z5) - (x3 + x5) * (z2 + z5);

  *dvdz =
      -(y1 + y2) * (x0 + x1) + (y0 + y1) * (x1 + x2) -
      (y0 + y4) * (x3 + x4) + (y3 + y4) * (x0 + x4) +
      (y2 + y5) * (x3 + x5) - (y3 + y5) * (x2 + x5);

  *dvdx *= twelfth;
  *dvdy *= twelfth;
  *dvdz *= twelfth;
}

/******************************************/

void CalcElemVolumeDerivative(Real_t *const pfx,
                              Real_t *const pfy,
                              Real_t *const pfz,
                              const Real_t *const x,
                              const Real_t *const y,
                              const Real_t *const z)
{
  VoluDer(x[1], x[2], x[3], x[4], x[5], x[7],
          y[1], y[2], y[3], y[4], y[5], y[7],
          z[1], z[2], z[3], z[4], z[5], z[7],
          &pfx[0], &pfy[0], &pfz[0]);
  VoluDer(x[0], x[1], x[2], x[7], x[4], x[6],
          y[0], y[1], y[2], y[7], y[4], y[6],
          z[0], z[1], z[2], z[7], z[4], z[6],
          &pfx[3], &pfy[3], &pfz[3]);
  VoluDer(x[3], x[0], x[1], x[6], x[7], x[5],
          y[3], y[0], y[1], y[6], y[7], y[5],
          z[3], z[0], z[1], z[6], z[7], z[5],
          &pfx[2], &pfy[2], &pfz[2]);
  VoluDer(x[2], x[3], x[0], x[5], x[6], x[4],
          y[2], y[3], y[0], y[5], y[6], y[4],
          z[2], z[3], z[0], z[5], z[6], z[4],
          &pfx[1], &pfy[1], &pfz[1]);
  VoluDer(x[7], x[6], x[5], x[0], x[3], x[1],
          y[7], y[6], y[5], y[0], y[3], y[1],
          z[7], z[6], z[5], z[0], z[3], z[1],
          &pfx[4], &pfy[4], &pfz[4]);
  VoluDer(x[4], x[7], x[6], x[1], x[0], x[2],
          y[4], y[7], y[6], y[1], y[0], y[2],
          z[4], z[7], z[6], z[1], z[0], z[2],
          &pfx[5], &pfy[5], &pfz[5]);
  VoluDer(x[5], x[4], x[7], x[2], x[1], x[3],
          y[5], y[4], y[7], y[2], y[1], y[3],
          z[5], z[4], z[7], z[2], z[1], z[3],
          &pfx[6], &pfy[6], &pfz[6]);
  VoluDer(x[6], x[5], x[4], x[3], x[2], x[0],
          y[6], y[5], y[4], y[3], y[2], y[0],
          z[6], z[5], z[4], z[3], z[2], z[0],
          &pfx[7], &pfy[7], &pfz[7]);
}
