/*
  Charm++ version of LULESH 2.0

  Ported from MPI version by converting MPI communication patterns
  to Charm++ entry methods and chare arrays.

  Original copyright notice:

  Copyright (c) 2010-2013.
  Lawrence Livermore National Security, LLC.
  Produced at the Lawrence Livermore National Laboratory.
  LLNL-CODE-461231
  All rights reserved.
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
#include <cmath>

// Computational functions are in separate lulesh-compute.C file

// Message type constants are defined in lulesh.h

// Read-only global variables
/*readonly*/ CProxy_Main mainProxy;
/*readonly*/ CProxy_LuleshChare luleshArray;
/*readonly*/ int numElements;
/*readonly*/ int nx;
/*readonly*/ int tp;
/*readonly*/ int numReg;
/*readonly*/ int balance;
/*readonly*/ int cost;
/*readonly*/ int its;
/*readonly*/ int quiet;
/*readonly*/ int showProg;
/*readonly*/ int viz;
/*readonly*/ int numFiles;
/*readonly*/ double stoptime;
/*readonly*/ double dtfixed;

// Custom reduction for minimum timestep
CkReduction::reducerType min_real;

/*initnode*/
void registerMinReal(void)
{
  min_real = CkReduction::addReducer(minReal);
}

CkReductionMsg *minReal(int nMsg, CkReductionMsg **msgs)
{
  double ret = 1.0e+20; // Large initial value

  for (int i = 0; i < nMsg; i++)
  {
    // Handle different message sizes (timestep vs termination)
    if (msgs[i]->getSize() == sizeof(double))
    {
      // Regular timestep contribution
      double m = *(double *)msgs[i]->getData();
      ret = (ret < m) ? ret : m; // Take minimum
    }
    // Ignore other sizes (termination messages, etc.)
  }

  return CkReductionMsg::buildNew(sizeof(double), &ret);
}

// Message classes
class BoundaryMsg : public CMessage_BoundaryMsg
{
public:
  int msgType;
  int faceId;
  int numFields;
  int dataSize;
  double *data;

  static BoundaryMsg *create(int type, int face, int fields, int size)
  {
    BoundaryMsg *msg = new (size * sizeof(double)) BoundaryMsg;
    msg->msgType = type;
    msg->faceId = face;
    msg->numFields = fields;
    msg->dataSize = size;
    msg->data = (double *)((char *)msg + sizeof(BoundaryMsg));
    return msg;
  }
};

class ReductionMsg : public CMessage_ReductionMsg
{
public:
  double dtcourant;
  double dthydro;
  double gnewdt;
  int elemId;

  ReductionMsg(double dc, double dh, double gdt, int eid) : dtcourant(dc), dthydro(dh), gnewdt(gdt), elemId(eid) {}
};

class InitMsg : public CMessage_InitMsg
{
public:
  double einit;

  InitMsg(double e) : einit(e) {}
};

//
// Main chare implementation
//
Main::Main(CkArgMsg *m)
{
  CkPrintf("LULESH 2.0 Charm++ Version\n");

  // Parse command line arguments
  struct cmdLineOpts opts;
  opts.its = 9999999;
  opts.nx = 30;
  opts.numReg = 11;
  opts.numFiles = 1;
  opts.showProg = 0;
  opts.quiet = 0;
  opts.viz = 0;
  opts.balance = 1;
  opts.cost = 1;

  ParseCommandLineOptions(m->argc, m->argv, 0, &opts);

  // Set global readonly variables
  nx = opts.nx;
  numReg = opts.numReg;
  balance = opts.balance;
  cost = opts.cost;
  its = opts.its;
  quiet = opts.quiet;
  showProg = opts.showProg;
  viz = opts.viz;
  numFiles = opts.numFiles;
  stoptime = 1.0e-2;
  dtfixed = -1.0e-6;

  // Calculate domain decomposition
  int numPEs = CkNumPes();
  tp = (int)(cbrt((double)numPEs) + 0.5);

  if (tp * tp * tp != numPEs)
  {
    CkAbort("Number of processors must be a perfect cube (1, 8, 27, 64, ...)");
  }

  numElements = tp * tp * tp;

  if (!quiet)
  {
    CkPrintf("Running problem size %d^3 per domain until completion\n", nx);
    CkPrintf("Num processors: %d\n", numPEs);
    CkPrintf("Total number of elements: %ld\n", (long)numElements * nx * nx * nx);
    CkPrintf("Domain decomposition: %d x %d x %d\n", tp, tp, tp);
  }

  // Store proxy references
  mainProxy = thisProxy;

  // Validate perfect cube constraint for 3D decomposition
  int totalProcs = CkNumPes();
  int cubeRoot = (int)(cbrt(totalProcs) + 0.5);
  if (cubeRoot * cubeRoot * cubeRoot != totalProcs)
  {
    CkPrintf("ERROR: Number of processors must be a perfect cube (1, 8, 27, 64, ...)\n");
    CkPrintf("Given: %d processors\n", totalProcs);
    CkAbort("Invalid processor count");
  }

  // Initialize timing
  startTime = CkWallTimer();
  completedChares = 0;
  totalIterations = its;
  currentIteration = 0;

  // Calculate initial energy for Sedov blast
  const Real_t ebase = Real_t(3.948746e+7);
  Real_t scale = (nx * tp) / Real_t(45.0);
  Real_t einit = ebase * scale * scale * scale;

  // Create the chare array with initialization message
  CkArrayOptions arrayOpts(tp, tp, tp);
  InitMsg *initMsg = new InitMsg(einit);
  luleshArray = CProxy_LuleshChare::ckNew(initMsg, arrayOpts);

<<<<<<< Updated upstream
  // Set up reduction client for SDAG synchronization
  CkCallback *cb = new CkCallback(CkReductionTarget(LuleshChare, allReduceDone), luleshArray);
=======
  // Set up reduction client for LULESH 1.0 style timestep coordination
  CkCallback *cb = new CkCallback(CkReductionTarget(LuleshChare, updateTimeIncrement), luleshArray);
>>>>>>> Stashed changes
  luleshArray.ckSetReductionClient(cb);

  // Start SDAG simulation on all chares
  luleshArray.runSimulation();

  delete m;
}

void Main::timeStepComplete()
{
  // This method is no longer used with SDAG
  // SDAG handles the simulation loop coordination
}

void Main::allDone()
{
  // Called when all chares have completed their SDAG simulation
  double elapsed = CkWallTimer() - startTime;

  if (!quiet)
  {
    CkPrintf("Simulation completed in %f seconds\n", elapsed);
    CkPrintf("Total iterations: %d\n", totalIterations);
  }

  CkExit();
}

void Main::reductionComplete(CkReductionMsg *msg)
{
<<<<<<< Updated upstream
  // Handle global reductions for timestep calculation
  double *data = (double *)msg->getData();
  // Use the reduced minimum timestep value
  // double globalMinDt = data[0];

  // Broadcast new timestep to all chares
  // This would need to be implemented with a proper message

=======
  // OLD METHOD - no longer used with LULESH 1.0 style timestep coordination
  // The timestep reduction is now handled directly by the updateTimeIncrement
  // reduction target in the SDAG pattern
>>>>>>> Stashed changes
  delete msg;
}

//
// LuleshChare implementation
//
LuleshChare::LuleshChare(InitMsg *msg)
{
  // Get my array index
  int myX = thisIndex.x;
  int myY = thisIndex.y;
  int myZ = thisIndex.z;

  // Create domain
  domain = new Domain(myX, myY, myZ, nx, tp, numReg, balance, cost);

  // Initialize energy for Sedov blast (only for corner domain at origin)
  if (myX == 0 && myY == 0 && myZ == 0)
  {
    domain->e(0) = msg->einit;
    // Don't initialize pressure here - let it be computed in the first time step
  }

  // Set initial deltatime based on analytic CFL calculation
  domain->deltatime() = (Real_t(.5) * cbrt(domain->volo(0))) /
                        sqrt(Real_t(2.0) * msg->einit);

  // Debug: Check initial domain state
<<<<<<< Updated upstream
  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] Constructor: elem0 vol=%.6e, volo=%.6e, numElem=%d\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->v(0), domain->volo(0), domain->numElem());
    CkPrintf("CHARM++ [%d,%d,%d] Constructor: domain size=%dx%dx%d\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->sizeX(), domain->sizeY(), domain->sizeZ());
  }
=======
  // if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  // {
  //     CkPrintf("CHARM++ [%d,%d,%d] Constructor: elem0 vol=%.6e, volo=%.6e, numElem=%d\n",
  //              thisIndex.x, thisIndex.y, thisIndex.z, domain->v(0), domain->volo(0), domain->numElem());
  //     CkPrintf("CHARM++ [%d,%d,%d] Constructor: domain size=%dx%dx%d\n",
  //              thisIndex.x, thisIndex.y, thisIndex.z, domain->sizeX(), domain->sizeY(), domain->sizeZ());
  // }
>>>>>>> Stashed changes

  pendingBoundaryMsgs = 0;
  for (int i = 0; i < 26; i++)
  {
    boundaryMsgCount[i] = 0;
  }

  // Initialize SDAG variables
  maxIterations = its; // Get from global variable
  iterations = 0;
<<<<<<< Updated upstream
=======
  simulationComplete = false;
>>>>>>> Stashed changes

  delete msg;

  // SDAG initialization happens automatically
}

LuleshChare::~LuleshChare()
{
  delete domain;
}

void LuleshChare::timeStep()
{
  // Increment time
  TimeIncrement(*domain);

  // Perform Lagrangian step
  lagrangeNodal();
}

void LuleshChare::lagrangeNodal()
{
<<<<<<< Updated upstream
  CkPrintf("[ALWAYS] Chare (%d,%d,%d): Starting lagrangeNodal\n",
           thisIndex.x, thisIndex.y, thisIndex.z);

  // const Real_t delt = domain->deltatime();
  // Real_t u_cut = domain->u_cut();

  // Calculate forces
  CalcForceForNodes(*domain);

  // Send boundary data for force calculation
  sendBoundaryData();

=======
  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] lagrangeNodal: cycle=%d, dt=%.6e\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->cycle(), domain->deltatime());
  }
  // const Real_t delt = domain->deltatime();
  // Real_t u_cut = domain->u_cut();

  // Calculate forces
  CalcForceForNodes(*domain);

  // Send boundary data for force calculation
  sendBoundaryData();

>>>>>>> Stashed changes
  // The rest of the computation will continue in boundaryExchangeComplete
}

void LuleshChare::sendBoundaryData()
{
<<<<<<< Updated upstream
  CkPrintf("[ALWAYS] Chare (%d,%d,%d): Starting sendBoundaryData, tp=%d\n",
           thisIndex.x, thisIndex.y, thisIndex.z, tp);

#ifdef LULESH_DEBUG
  CkPrintf("[DEBUG] Chare (%d,%d,%d): Starting sendBoundaryData\n",
           thisIndex.x, thisIndex.y, thisIndex.z);
#endif

  // Determine which neighbors to communicate with
  int myX = thisIndex.x;
  int myY = thisIndex.y;
  int myZ = thisIndex.z;

  bool rowMin = (myY > 0);
  bool rowMax = (myY < tp - 1);
  bool colMin = (myX > 0);
  bool colMax = (myX < tp - 1);
  bool planeMin = (myZ > 0);
  bool planeMax = (myZ < tp - 1);

  CkPrintf("[ALWAYS] Chare (%d,%d,%d): tp=%d, Neighbors - rowMin:%d rowMax:%d colMin:%d colMax:%d planeMin:%d planeMax:%d\n",
           myX, myY, myZ, tp, rowMin, rowMax, colMin, colMax, planeMin, planeMax);

#ifdef LULESH_DEBUG
  CkPrintf("[DEBUG] Chare (%d,%d,%d): Neighbors - rowMin:%d rowMax:%d colMin:%d colMax:%d planeMin:%d planeMax:%d\n",
           myX, myY, myZ, rowMin, rowMax, colMin, colMax, planeMin, planeMax);
#endif

  int msgCount = 0;

  // Send to face neighbors
  if (planeMin)
  {
    // Send to (x, y, z-1)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 0, 3, domain->sizeX() * domain->sizeY());
    // Pack force data into message
    // ... (data packing code) ...
    thisProxy(myX, myY, myZ - 1).recvBoundaryData(msg);
    msgCount++;
  }

  if (planeMax)
  {
    // Send to (x, y, z+1)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 1, 3, domain->sizeX() * domain->sizeY());
    // Pack force data into message
    thisProxy(myX, myY, myZ + 1).recvBoundaryData(msg);
    msgCount++;
  }

  if (rowMin)
  {
    // Send to (x, y-1, z)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 2, 3, domain->sizeX() * domain->sizeZ());
    thisProxy(myX, myY - 1, myZ).recvBoundaryData(msg);
    msgCount++;
  }

  if (rowMax)
  {
    // Send to (x, y+1, z)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 3, 3, domain->sizeX() * domain->sizeZ());
    thisProxy(myX, myY + 1, myZ).recvBoundaryData(msg);
    msgCount++;
  }

  if (colMin)
  {
    // Send to (x-1, y, z)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 4, 3, domain->sizeY() * domain->sizeZ());
=======
  // Determine which neighbors to communicate with
  int myX = thisIndex.x;
  int myY = thisIndex.y;
  int myZ = thisIndex.z;

  bool rowMin = (myY > 0);
  bool rowMax = (myY < tp - 1);
  bool colMin = (myX > 0);
  bool colMax = (myX < tp - 1);
  bool planeMin = (myZ > 0);
  bool planeMax = (myZ < tp - 1);

  int msgCount = 0;
  // Use dx, dy, dz to match MPI indexing exactly
  int dx = domain->sizeX() + 1;
  int dy = domain->sizeY() + 1;
  int dz = domain->sizeZ() + 1;

  // Helper to pack boundary face data - match MPI CommSend exactly
  auto packFaceData = [&](BoundaryMsg *msg, int face)
  {
    int idx = 0;
    if (face == 0)
    { // planeMin: send z=0 plane (indices 0 to dx*dy-1)
      for (int i = 0; i < dx * dy; ++i)
      {
        msg->data[idx++] = domain->fx(i);
        msg->data[idx++] = domain->fy(i);
        msg->data[idx++] = domain->fz(i);
      }
    }
    else if (face == 1)
    { // planeMax: send z=dz-1 plane
      for (int i = 0; i < dx * dy; ++i)
      {
        int nodeIdx = dx * dy * (dz - 1) + i;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (face == 2)
    { // rowMin: send y=0 face
      for (int i = 0; i < dz; ++i)
      {
        for (int j = 0; j < dx; ++j)
        {
          int nodeIdx = i * dx * dy + j;
          msg->data[idx++] = domain->fx(nodeIdx);
          msg->data[idx++] = domain->fy(nodeIdx);
          msg->data[idx++] = domain->fz(nodeIdx);
        }
      }
    }
    else if (face == 3)
    { // rowMax: send y=dy-1 face
      for (int i = 0; i < dz; ++i)
      {
        for (int j = 0; j < dx; ++j)
        {
          int nodeIdx = dx * (dy - 1) + i * dx * dy + j;
          msg->data[idx++] = domain->fx(nodeIdx);
          msg->data[idx++] = domain->fy(nodeIdx);
          msg->data[idx++] = domain->fz(nodeIdx);
        }
      }
    }
    else if (face == 4)
    { // colMin: send x=0 face
      for (int i = 0; i < dz; ++i)
      {
        for (int j = 0; j < dy; ++j)
        {
          int nodeIdx = i * dx * dy + j * dx;
          msg->data[idx++] = domain->fx(nodeIdx);
          msg->data[idx++] = domain->fy(nodeIdx);
          msg->data[idx++] = domain->fz(nodeIdx);
        }
      }
    }
    else if (face == 5)
    { // colMax: send x=dx-1 face
      for (int i = 0; i < dz; ++i)
      {
        for (int j = 0; j < dy; ++j)
        {
          int nodeIdx = dx - 1 + i * dx * dy + j * dx;
          msg->data[idx++] = domain->fx(nodeIdx);
          msg->data[idx++] = domain->fy(nodeIdx);
          msg->data[idx++] = domain->fz(nodeIdx);
        }
      }
    }
  };

  // Send to face neighbors
  if (planeMin)
  {
    // Send to (x, y, z-1)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 0, 3, dx * dy * 3);
    packFaceData(msg, 0);
    thisProxy(myX, myY, myZ - 1).recvBoundaryData(msg);
    msgCount++;
  }

  if (planeMax)
  {
    // Send to (x, y, z+1)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 1, 3, dx * dy * 3);
    packFaceData(msg, 1);
    thisProxy(myX, myY, myZ + 1).recvBoundaryData(msg);
    msgCount++;
  }

  if (rowMin)
  {
    // Send to (x, y-1, z)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 2, 3, dx * dz * 3);
    packFaceData(msg, 2);
    thisProxy(myX, myY - 1, myZ).recvBoundaryData(msg);
    msgCount++;
  }

  if (rowMax)
  {
    // Send to (x, y+1, z)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 3, 3, dx * dz * 3);
    packFaceData(msg, 3);
    thisProxy(myX, myY + 1, myZ).recvBoundaryData(msg);
    msgCount++;
  }

  if (colMin)
  {
    // Send to (x-1, y, z)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 4, 3, dy * dz * 3);
    packFaceData(msg, 4);
>>>>>>> Stashed changes
    thisProxy(myX - 1, myY, myZ).recvBoundaryData(msg);
    msgCount++;
  }

  if (colMax)
  {
    // Send to (x+1, y, z)
<<<<<<< Updated upstream
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 5, 3, domain->sizeY() * domain->sizeZ());
=======
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 5, 3, dy * dz * 3);
    packFaceData(msg, 5);
>>>>>>> Stashed changes
    thisProxy(myX + 1, myY, myZ).recvBoundaryData(msg);
    msgCount++;
  }

<<<<<<< Updated upstream
  // Send to edge neighbors (12 edges)
  // XI direction edges (4 edges)
  if (rowMin && planeMin)
  {
    // Edge XI_M_ETA_M_ZETA_M to XI_M_ETA_M_ZETA_P
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_XI_M_ETA_M, 3, domain->sizeX());
    // Pack edge data: forces along X direction
    packEdgeData(msg, EDGE_XI_M_ETA_M);
    thisProxy(myX, myY - 1, myZ - 1).recvEdgeData(msg);
    msgCount++;
  }

  if (rowMin && planeMax)
  {
    // Edge XI_M_ETA_M_ZETA_P
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_XI_M_ETA_P, 3, domain->sizeX());
    packEdgeData(msg, EDGE_XI_M_ETA_P);
    thisProxy(myX, myY - 1, myZ + 1).recvEdgeData(msg);
    msgCount++;
  }

  if (rowMax && planeMin)
  {
    // Edge XI_P_ETA_M_ZETA_M
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_XI_P_ETA_M, 3, domain->sizeX());
    packEdgeData(msg, EDGE_XI_P_ETA_M);
    thisProxy(myX, myY + 1, myZ - 1).recvEdgeData(msg);
    msgCount++;
  }

  if (rowMax && planeMax)
  {
    // Edge XI_P_ETA_P_ZETA_P
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_XI_P_ETA_P, 3, domain->sizeX());
    packEdgeData(msg, EDGE_XI_P_ETA_P);
    thisProxy(myX, myY + 1, myZ + 1).recvEdgeData(msg);
    msgCount++;
  }

  // ETA direction edges (4 edges)
  if (colMin && planeMin)
  {
    // Edge ETA_M_ZETA_M
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_ETA_M_ZETA_M, 3, domain->sizeY());
    packEdgeData(msg, EDGE_ETA_M_ZETA_M);
    thisProxy(myX - 1, myY, myZ - 1).recvEdgeData(msg);
    msgCount++;
  }

  if (colMin && planeMax)
  {
    // Edge ETA_M_ZETA_P
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_ETA_M_ZETA_P, 3, domain->sizeY());
    packEdgeData(msg, EDGE_ETA_M_ZETA_P);
    thisProxy(myX - 1, myY, myZ + 1).recvEdgeData(msg);
    msgCount++;
  }

  if (colMax && planeMin)
  {
    // Edge ETA_P_ZETA_M
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_ETA_P_ZETA_M, 3, domain->sizeY());
    packEdgeData(msg, EDGE_ETA_P_ZETA_M);
=======
  // Helper to pack edge data - match MPI CommSend exactly
  auto packEdgeData = [&](BoundaryMsg *msg, int edgeId)
  {
    int idx = 0;
    if (edgeId == 0)
    { // rowMin & colMin edge (along z-axis)
      for (int i = 0; i < dz; ++i)
      {
        int nodeIdx = i * dx * dy;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (edgeId == 1)
    { // rowMin & planeMin edge (along x-axis)
      for (int i = 0; i < dx; ++i)
      {
        msg->data[idx++] = domain->fx(i);
        msg->data[idx++] = domain->fy(i);
        msg->data[idx++] = domain->fz(i);
      }
    }
    else if (edgeId == 2)
    { // colMin & planeMin edge (along y-axis)
      for (int i = 0; i < dy; ++i)
      {
        int nodeIdx = i * dx;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (edgeId == 3)
    { // rowMax & colMax edge (along z-axis)
      for (int i = 0; i < dz; ++i)
      {
        int nodeIdx = dx * dy - 1 + i * dx * dy;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (edgeId == 4)
    { // rowMax & planeMax edge (along x-axis)
      for (int i = 0; i < dx; ++i)
      {
        int nodeIdx = dx * (dy - 1) + dx * dy * (dz - 1) + i;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (edgeId == 5)
    { // colMax & planeMax edge (along y-axis)
      for (int i = 0; i < dy; ++i)
      {
        int nodeIdx = dx * dy * (dz - 1) + dx - 1 + i * dx;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (edgeId == 6)
    { // rowMax & colMin edge (along z-axis)
      for (int i = 0; i < dz; ++i)
      {
        int nodeIdx = dx * (dy - 1) + i * dx * dy;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (edgeId == 7)
    { // rowMin & planeMax edge (along x-axis)
      for (int i = 0; i < dx; ++i)
      {
        int nodeIdx = dx * dy * (dz - 1) + i;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (edgeId == 8)
    { // colMin & planeMax edge (along y-axis)
      for (int i = 0; i < dy; ++i)
      {
        int nodeIdx = dx * dy * (dz - 1) + i * dx;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (edgeId == 9)
    { // rowMin & colMax edge (along z-axis)
      for (int i = 0; i < dz; ++i)
      {
        int nodeIdx = dx - 1 + i * dx * dy;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (edgeId == 10)
    { // rowMax & planeMin edge (along x-axis)
      for (int i = 0; i < dx; ++i)
      {
        int nodeIdx = dx * (dy - 1) + i;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
    else if (edgeId == 11)
    { // colMax & planeMin edge (along y-axis)
      for (int i = 0; i < dy; ++i)
      {
        int nodeIdx = dx - 1 + i * dx;
        msg->data[idx++] = domain->fx(nodeIdx);
        msg->data[idx++] = domain->fy(nodeIdx);
        msg->data[idx++] = domain->fz(nodeIdx);
      }
    }
  };

  // Send to edge neighbors
  if (rowMin && colMin)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 0, 3, dz * 3);
    packEdgeData(msg, 0);
    thisProxy(myX - 1, myY - 1, myZ).recvEdgeData(msg);
    msgCount++;
  }
  if (rowMin && planeMin)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 1, 3, dx * 3);
    packEdgeData(msg, 1);
    thisProxy(myX, myY - 1, myZ - 1).recvEdgeData(msg);
    msgCount++;
  }
  if (colMin && planeMin)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 2, 3, dy * 3);
    packEdgeData(msg, 2);
    thisProxy(myX - 1, myY, myZ - 1).recvEdgeData(msg);
    msgCount++;
  }
  if (rowMax && colMax)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 3, 3, dz * 3);
    packEdgeData(msg, 3);
    thisProxy(myX + 1, myY + 1, myZ).recvEdgeData(msg);
    msgCount++;
  }
  if (rowMax && planeMax)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 4, 3, dx * 3);
    packEdgeData(msg, 4);
    thisProxy(myX, myY + 1, myZ + 1).recvEdgeData(msg);
    msgCount++;
  }
  if (colMax && planeMax)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 5, 3, dy * 3);
    packEdgeData(msg, 5);
    thisProxy(myX + 1, myY, myZ + 1).recvEdgeData(msg);
    msgCount++;
  }
  if (rowMax && colMin)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 6, 3, dz * 3);
    packEdgeData(msg, 6);
    thisProxy(myX - 1, myY + 1, myZ).recvEdgeData(msg);
    msgCount++;
  }
  if (rowMin && planeMax)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 7, 3, dx * 3);
    packEdgeData(msg, 7);
    thisProxy(myX, myY - 1, myZ + 1).recvEdgeData(msg);
    msgCount++;
  }
  if (colMin && planeMax)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 8, 3, dy * 3);
    packEdgeData(msg, 8);
    thisProxy(myX - 1, myY, myZ + 1).recvEdgeData(msg);
    msgCount++;
  }
  if (rowMin && colMax)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 9, 3, dz * 3);
    packEdgeData(msg, 9);
    thisProxy(myX + 1, myY - 1, myZ).recvEdgeData(msg);
    msgCount++;
  }
  if (rowMax && planeMin)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 10, 3, dx * 3);
    packEdgeData(msg, 10);
    thisProxy(myX, myY + 1, myZ - 1).recvEdgeData(msg);
    msgCount++;
  }
  if (colMax && planeMin)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 11, 3, dy * 3);
    packEdgeData(msg, 11);
>>>>>>> Stashed changes
    thisProxy(myX + 1, myY, myZ - 1).recvEdgeData(msg);
    msgCount++;
  }

<<<<<<< Updated upstream
  if (colMax && planeMax)
  {
    // Edge ETA_P_ZETA_P
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_ETA_P_ZETA_P, 3, domain->sizeY());
    packEdgeData(msg, EDGE_ETA_P_ZETA_P);
    thisProxy(myX + 1, myY, myZ + 1).recvEdgeData(msg);
    msgCount++;
  }

  // ZETA direction edges (4 edges)
  if (colMin && rowMin)
  {
    // Edge XI_M_ETA_M (along ZETA)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_XI_M_ETA_M, 3, domain->sizeZ());
    packEdgeData(msg, EDGE_XI_M_ETA_M);
    thisProxy(myX - 1, myY - 1, myZ).recvEdgeData(msg);
    msgCount++;
  }

  if (colMin && rowMax)
  {
    // Edge XI_M_ETA_P (along ZETA)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_XI_M_ETA_P, 3, domain->sizeZ());
    packEdgeData(msg, EDGE_XI_M_ETA_P);
    thisProxy(myX - 1, myY + 1, myZ).recvEdgeData(msg);
    msgCount++;
  }

  if (colMax && rowMin)
  {
    // Edge XI_P_ETA_M (along ZETA)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_XI_P_ETA_M, 3, domain->sizeZ());
    packEdgeData(msg, EDGE_XI_P_ETA_M);
    thisProxy(myX + 1, myY - 1, myZ).recvEdgeData(msg);
    msgCount++;
  }

  if (colMax && rowMax)
  {
    // Edge XI_P_ETA_P (along ZETA)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, EDGE_XI_P_ETA_P, 3, domain->sizeZ());
    packEdgeData(msg, EDGE_XI_P_ETA_P);
    thisProxy(myX + 1, myY + 1, myZ).recvEdgeData(msg);
    msgCount++;
  }

  // Send to corner neighbors (8 corners)
  if (colMin && rowMin && planeMin)
  {
    // Corner at logical coord (0, 0, 0)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, CORNER_XI_M_ETA_M_ZETA_M, 3, 1);
    packCornerData(msg, CORNER_XI_M_ETA_M_ZETA_M);
    thisProxy(myX - 1, myY - 1, myZ - 1).recvCornerData(msg);
    msgCount++;
  }

  if (colMin && rowMin && planeMax)
  {
    // Corner at logical coord (0, 0, 1)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, CORNER_XI_M_ETA_M_ZETA_P, 3, 1);
    packCornerData(msg, CORNER_XI_M_ETA_M_ZETA_P);
    thisProxy(myX - 1, myY - 1, myZ + 1).recvCornerData(msg);
    msgCount++;
  }

  if (colMin && rowMax && planeMin)
  {
    // Corner at logical coord (0, 1, 0)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, CORNER_XI_M_ETA_P_ZETA_M, 3, 1);
    packCornerData(msg, CORNER_XI_M_ETA_P_ZETA_M);
    thisProxy(myX - 1, myY + 1, myZ - 1).recvCornerData(msg);
    msgCount++;
  }

  if (colMin && rowMax && planeMax)
  {
    // Corner at logical coord (0, 1, 1)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, CORNER_XI_M_ETA_P_ZETA_P, 3, 1);
    packCornerData(msg, CORNER_XI_M_ETA_P_ZETA_P);
    thisProxy(myX - 1, myY + 1, myZ + 1).recvCornerData(msg);
    msgCount++;
  }

  if (colMax && rowMin && planeMin)
  {
    // Corner at logical coord (1, 0, 0)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, CORNER_XI_P_ETA_M_ZETA_M, 3, 1);
    packCornerData(msg, CORNER_XI_P_ETA_M_ZETA_M);
    thisProxy(myX + 1, myY - 1, myZ - 1).recvCornerData(msg);
    msgCount++;
  }

  if (colMax && rowMin && planeMax)
  {
    // Corner at logical coord (1, 0, 1)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, CORNER_XI_P_ETA_M_ZETA_P, 3, 1);
    packCornerData(msg, CORNER_XI_P_ETA_M_ZETA_P);
    thisProxy(myX + 1, myY - 1, myZ + 1).recvCornerData(msg);
    msgCount++;
  }

  if (colMax && rowMax && planeMin)
  {
    // Corner at logical coord (1, 1, 0)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, CORNER_XI_P_ETA_P_ZETA_M, 3, 1);
    packCornerData(msg, CORNER_XI_P_ETA_P_ZETA_M);
    thisProxy(myX + 1, myY + 1, myZ - 1).recvCornerData(msg);
    msgCount++;
  }

  if (colMax && rowMax && planeMax)
  {
    // Corner at logical coord (1, 1, 1)
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, CORNER_XI_P_ETA_P_ZETA_P, 3, 1);
    packCornerData(msg, CORNER_XI_P_ETA_P_ZETA_P);
=======
  // Helper to pack corner data
  auto packCornerData = [&](BoundaryMsg *msg, int cornerId)
  {
    int nodeIdx = 0;
    if (cornerId == 0)
    { // corner at (0, 0, 0)
      nodeIdx = 0;
    }
    else if (cornerId == 1)
    { // corner at (0, 0, 1)
      nodeIdx = dx * dy * (dz - 1);
    }
    else if (cornerId == 2)
    { // corner at (1, 0, 0)
      nodeIdx = dx - 1;
    }
    else if (cornerId == 3)
    { // corner at (1, 0, 1)
      nodeIdx = dx - 1 + dx * dy * (dz - 1);
    }
    else if (cornerId == 4)
    { // corner at (0, 1, 0)
      nodeIdx = dx * (dy - 1);
    }
    else if (cornerId == 5)
    { // corner at (0, 1, 1)
      nodeIdx = dx * (dy - 1) + dx * dy * (dz - 1);
    }
    else if (cornerId == 6)
    { // corner at (1, 1, 0)
      nodeIdx = dx * dy - 1;
    }
    else if (cornerId == 7)
    { // corner at (1, 1, 1)
      nodeIdx = dx * dy * dz - 1;
    }
    msg->data[0] = domain->fx(nodeIdx);
    msg->data[1] = domain->fy(nodeIdx);
    msg->data[2] = domain->fz(nodeIdx);
  };

  // Send to corner neighbors
  if (rowMin && colMin && planeMin)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 0, 3, 3);
    packCornerData(msg, 0);
    thisProxy(myX - 1, myY - 1, myZ - 1).recvCornerData(msg);
    msgCount++;
  }
  if (rowMin && colMin && planeMax)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 1, 3, 3);
    packCornerData(msg, 1);
    thisProxy(myX - 1, myY - 1, myZ + 1).recvCornerData(msg);
    msgCount++;
  }
  if (rowMin && colMax && planeMin)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 2, 3, 3);
    packCornerData(msg, 2);
    thisProxy(myX + 1, myY - 1, myZ - 1).recvCornerData(msg);
    msgCount++;
  }
  if (rowMin && colMax && planeMax)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 3, 3, 3);
    packCornerData(msg, 3);
    thisProxy(myX + 1, myY - 1, myZ + 1).recvCornerData(msg);
    msgCount++;
  }
  if (rowMax && colMin && planeMin)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 4, 3, 3);
    packCornerData(msg, 4);
    thisProxy(myX - 1, myY + 1, myZ - 1).recvCornerData(msg);
    msgCount++;
  }
  if (rowMax && colMin && planeMax)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 5, 3, 3);
    packCornerData(msg, 5);
    thisProxy(myX - 1, myY + 1, myZ + 1).recvCornerData(msg);
    msgCount++;
  }
  if (rowMax && colMax && planeMin)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 6, 3, 3);
    packCornerData(msg, 6);
    thisProxy(myX + 1, myY + 1, myZ - 1).recvCornerData(msg);
    msgCount++;
  }
  if (rowMax && colMax && planeMax)
  {
    BoundaryMsg *msg = BoundaryMsg::create(MSG_COMM_SBN, 7, 3, 3);
    packCornerData(msg, 7);
>>>>>>> Stashed changes
    thisProxy(myX + 1, myY + 1, myZ + 1).recvCornerData(msg);
    msgCount++;
  }

  // Set expected message count
  pendingBoundaryMsgs = msgCount;

<<<<<<< Updated upstream
#ifdef LULESH_DEBUG
  CkPrintf("[DEBUG] Chare (%d,%d,%d): Sending %d boundary messages (faces: %d, edges: %d, corners: %d)\n",
           myX, myY, myZ, msgCount, 6, 12, 8); // Rough estimate for logging
#endif

  // If no messages to send/receive, proceed immediately
  if (msgCount == 0)
  {
    CkPrintf("[ALWAYS] Chare (%d,%d,%d): No boundary messages needed, calling boundaryExchangeComplete immediately\n",
             myX, myY, myZ);
    boundaryExchangeComplete();
  }
  else
  {
    CkPrintf("[ALWAYS] Chare (%d,%d,%d): Sent %d boundary messages, waiting for responses\n",
             myX, myY, myZ, msgCount);
  }
=======
  // If no messages to send/receive, proceed immediately
  if (msgCount == 0)
  {
    boundaryExchangeComplete();
  }
>>>>>>> Stashed changes
}

void LuleshChare::recvBoundaryData(BoundaryMsg *msg)
{
<<<<<<< Updated upstream
#ifdef LULESH_DEBUG
  CkPrintf("[DEBUG] Chare (%d,%d,%d): Received boundary data from face %d\n",
           thisIndex.x, thisIndex.y, thisIndex.z, msg->faceId);
#endif

  // Process received boundary data
  // Use msg->faceId to determine which face this data is for
  // ... (unpack and apply data) ...
=======
  // Unpack and apply received boundary force data - match MPI CommSBN exactly
  int dx = domain->sizeX() + 1;
  int dy = domain->sizeY() + 1;
  int dz = domain->sizeZ() + 1;
  int face = msg->faceId;
  int idx = 0;

  // Apply boundary data based on face - exact MPI CommSBN indexing
  if (face == 0)
  { // Received from z-1 neighbor, apply to z=0 plane
    for (int i = 0; i < dx * dy; ++i)
    {
      domain->fx(i) += msg->data[idx++];
      domain->fy(i) += msg->data[idx++];
      domain->fz(i) += msg->data[idx++];
    }
  }
  else if (face == 1)
  { // Received from z+1 neighbor, apply to z=dz-1 plane
    for (int i = 0; i < dx * dy; ++i)
    {
      int nodeIdx = dx * dy * (dz - 1) + i;
      domain->fx(nodeIdx) += msg->data[idx++];
      domain->fy(nodeIdx) += msg->data[idx++];
      domain->fz(nodeIdx) += msg->data[idx++];
    }
  }
  else if (face == 2)
  { // Received from y-1 neighbor, apply to y=0 face
    for (int i = 0; i < dz; ++i)
    {
      for (int j = 0; j < dx; ++j)
      {
        int nodeIdx = i * dx * dy + j;
        domain->fx(nodeIdx) += msg->data[idx++];
        domain->fy(nodeIdx) += msg->data[idx++];
        domain->fz(nodeIdx) += msg->data[idx++];
      }
    }
  }
  else if (face == 3)
  { // Received from y+1 neighbor, apply to y=dy-1 face
    for (int i = 0; i < dz; ++i)
    {
      for (int j = 0; j < dx; ++j)
      {
        int nodeIdx = dx * (dy - 1) + i * dx * dy + j;
        domain->fx(nodeIdx) += msg->data[idx++];
        domain->fy(nodeIdx) += msg->data[idx++];
        domain->fz(nodeIdx) += msg->data[idx++];
      }
    }
  }
  else if (face == 4)
  { // Received from x-1 neighbor, apply to x=0 face
    for (int i = 0; i < dz; ++i)
    {
      for (int j = 0; j < dy; ++j)
      {
        int nodeIdx = i * dx * dy + j * dx;
        domain->fx(nodeIdx) += msg->data[idx++];
        domain->fy(nodeIdx) += msg->data[idx++];
        domain->fz(nodeIdx) += msg->data[idx++];
      }
    }
  }
  else if (face == 5)
  { // Received from x+1 neighbor, apply to x=dx-1 face
    for (int i = 0; i < dz; ++i)
    {
      for (int j = 0; j < dy; ++j)
      {
        int nodeIdx = dx - 1 + i * dx * dy + j * dx;
        domain->fx(nodeIdx) += msg->data[idx++];
        domain->fy(nodeIdx) += msg->data[idx++];
        domain->fz(nodeIdx) += msg->data[idx++];
      }
    }
  }
>>>>>>> Stashed changes

  pendingBoundaryMsgs--;
  delete msg;

  checkBoundaryCompletion();
}

void LuleshChare::recvEdgeData(BoundaryMsg *msg)
{
<<<<<<< Updated upstream
#ifdef LULESH_DEBUG
  CkPrintf("[DEBUG] Chare (%d,%d,%d): Received edge data from edge %d\n",
           thisIndex.x, thisIndex.y, thisIndex.z, msg->faceId);
#endif

  // Process received edge data
  unpackEdgeData(msg);
=======
  int edgeId = msg->faceId;
  int dx = domain->sizeX() + 1;
  int dy = domain->sizeY() + 1;
  int dz = domain->sizeZ() + 1;
  int idx = 0;

  // Handle 12 possible edges based on edgeId
  if (edgeId == 0)
  { // rowMin & colMin edge (along z-axis)
    for (int i = 0; i < dz; ++i)
    {
      domain->fx(i * dx * dy) += msg->data[idx++];
      domain->fy(i * dx * dy) += msg->data[idx++];
      domain->fz(i * dx * dy) += msg->data[idx++];
    }
  }
  else if (edgeId == 1)
  { // rowMin & planeMin edge (along x-axis)
    for (int i = 0; i < dx; ++i)
    {
      domain->fx(i) += msg->data[idx++];
      domain->fy(i) += msg->data[idx++];
      domain->fz(i) += msg->data[idx++];
    }
  }
  else if (edgeId == 2)
  { // colMin & planeMin edge (along y-axis)
    for (int i = 0; i < dy; ++i)
    {
      domain->fx(i * dx) += msg->data[idx++];
      domain->fy(i * dx) += msg->data[idx++];
      domain->fz(i * dx) += msg->data[idx++];
    }
  }
  else if (edgeId == 3)
  { // rowMax & colMax edge (along z-axis)
    for (int i = 0; i < dz; ++i)
    {
      int nodeIdx = dx * dy - 1 + i * dx * dy;
      domain->fx(nodeIdx) += msg->data[idx++];
      domain->fy(nodeIdx) += msg->data[idx++];
      domain->fz(nodeIdx) += msg->data[idx++];
    }
  }
  else if (edgeId == 4)
  { // rowMax & planeMax edge (along x-axis)
    for (int i = 0; i < dx; ++i)
    {
      int nodeIdx = dx * (dy - 1) + dx * dy * (dz - 1) + i;
      domain->fx(nodeIdx) += msg->data[idx++];
      domain->fy(nodeIdx) += msg->data[idx++];
      domain->fz(nodeIdx) += msg->data[idx++];
    }
  }
  else if (edgeId == 5)
  { // colMax & planeMax edge (along y-axis)
    for (int i = 0; i < dy; ++i)
    {
      int nodeIdx = dx * dy * (dz - 1) + dx - 1 + i * dx;
      domain->fx(nodeIdx) += msg->data[idx++];
      domain->fy(nodeIdx) += msg->data[idx++];
      domain->fz(nodeIdx) += msg->data[idx++];
    }
  }
  else if (edgeId == 6)
  { // rowMax & colMin edge (along z-axis)
    for (int i = 0; i < dz; ++i)
    {
      int nodeIdx = dx * (dy - 1) + i * dx * dy;
      domain->fx(nodeIdx) += msg->data[idx++];
      domain->fy(nodeIdx) += msg->data[idx++];
      domain->fz(nodeIdx) += msg->data[idx++];
    }
  }
  else if (edgeId == 7)
  { // rowMin & planeMax edge (along x-axis)
    for (int i = 0; i < dx; ++i)
    {
      int nodeIdx = dx * dy * (dz - 1) + i;
      domain->fx(nodeIdx) += msg->data[idx++];
      domain->fy(nodeIdx) += msg->data[idx++];
      domain->fz(nodeIdx) += msg->data[idx++];
    }
  }
  else if (edgeId == 8)
  { // colMin & planeMax edge (along y-axis)
    for (int i = 0; i < dy; ++i)
    {
      int nodeIdx = dx * dy * (dz - 1) + i * dx;
      domain->fx(nodeIdx) += msg->data[idx++];
      domain->fy(nodeIdx) += msg->data[idx++];
      domain->fz(nodeIdx) += msg->data[idx++];
    }
  }
  else if (edgeId == 9)
  { // rowMin & colMax edge (along z-axis)
    for (int i = 0; i < dz; ++i)
    {
      int nodeIdx = dx - 1 + i * dx * dy;
      domain->fx(nodeIdx) += msg->data[idx++];
      domain->fy(nodeIdx) += msg->data[idx++];
      domain->fz(nodeIdx) += msg->data[idx++];
    }
  }
  else if (edgeId == 10)
  { // rowMax & planeMin edge (along x-axis)
    for (int i = 0; i < dx; ++i)
    {
      int nodeIdx = dx * (dy - 1) + i;
      domain->fx(nodeIdx) += msg->data[idx++];
      domain->fy(nodeIdx) += msg->data[idx++];
      domain->fz(nodeIdx) += msg->data[idx++];
    }
  }
  else if (edgeId == 11)
  { // colMax & planeMin edge (along y-axis)
    for (int i = 0; i < dy; ++i)
    {
      int nodeIdx = dx - 1 + i * dx;
      domain->fx(nodeIdx) += msg->data[idx++];
      domain->fy(nodeIdx) += msg->data[idx++];
      domain->fz(nodeIdx) += msg->data[idx++];
    }
  }
>>>>>>> Stashed changes

  pendingBoundaryMsgs--;
  delete msg;

  checkBoundaryCompletion();
}

void LuleshChare::recvCornerData(BoundaryMsg *msg)
{
<<<<<<< Updated upstream
#ifdef LULESH_DEBUG
  CkPrintf("[DEBUG] Chare (%d,%d,%d): Received corner data from corner %d\n",
           thisIndex.x, thisIndex.y, thisIndex.z, msg->faceId);
#endif

  // Process received corner data
  // Use msg->faceId to determine which corner this data is for
  unpackCornerData(msg);
=======
  int cornerId = msg->faceId;
  int dx = domain->sizeX() + 1;
  int dy = domain->sizeY() + 1;
  int dz = domain->sizeZ() + 1;
  int nodeIdx = 0;

  // Handle 8 possible corners based on cornerId
  if (cornerId == 0)
  { // corner at (0, 0, 0)
    nodeIdx = 0;
  }
  else if (cornerId == 1)
  { // corner at (0, 0, 1)
    nodeIdx = dx * dy * (dz - 1);
  }
  else if (cornerId == 2)
  { // corner at (1, 0, 0)
    nodeIdx = dx - 1;
  }
  else if (cornerId == 3)
  { // corner at (1, 0, 1)
    nodeIdx = dx - 1 + dx * dy * (dz - 1);
  }
  else if (cornerId == 4)
  { // corner at (0, 1, 0)
    nodeIdx = dx * (dy - 1);
  }
  else if (cornerId == 5)
  { // corner at (0, 1, 1)
    nodeIdx = dx * (dy - 1) + dx * dy * (dz - 1);
  }
  else if (cornerId == 6)
  { // corner at (1, 1, 0)
    nodeIdx = dx * dy - 1;
  }
  else if (cornerId == 7)
  { // corner at (1, 1, 1)
    nodeIdx = dx * dy * dz - 1;
  }

  // Apply corner data (3 force components)
  domain->fx(nodeIdx) += msg->data[0];
  domain->fy(nodeIdx) += msg->data[1];
  domain->fz(nodeIdx) += msg->data[2];
>>>>>>> Stashed changes

  pendingBoundaryMsgs--;
  delete msg;

  checkBoundaryCompletion();
<<<<<<< Updated upstream
}

// Helper function to pack edge data
void LuleshChare::packEdgeData(BoundaryMsg *msg, int edgeId)
{
  Index_t nx = domain->sizeX();
  Index_t ny = domain->sizeY();
  Index_t nz = domain->sizeZ();

  // Determine the edge endpoints and pack nodal force data
  double *msgData = msg->data;
  int idx = 0;

  switch (edgeId)
  {
  case EDGE_XI_M_ETA_M:
    // Edge along xi direction at eta_min, zeta varies
    for (Index_t k = 0; k < nz; ++k)
    {
      Index_t nodeIdx = k * ny * nx + 0 * nx + 0; // (0, 0, k)
      msgData[idx++] = domain->fx(nodeIdx);
      msgData[idx++] = domain->fy(nodeIdx);
      msgData[idx++] = domain->fz(nodeIdx);
    }
    break;

  case EDGE_XI_M_ETA_P:
    // Edge along xi direction at eta_max, zeta varies
    for (Index_t k = 0; k < nz; ++k)
    {
      Index_t nodeIdx = k * ny * nx + (ny - 1) * nx + 0; // (0, ny-1, k)
      msgData[idx++] = domain->fx(nodeIdx);
      msgData[idx++] = domain->fy(nodeIdx);
      msgData[idx++] = domain->fz(nodeIdx);
    }
    break;

  case EDGE_XI_P_ETA_M:
    // Edge along xi direction at eta_min, zeta varies
    for (Index_t k = 0; k < nz; ++k)
    {
      Index_t nodeIdx = k * ny * nx + 0 * nx + (nx - 1); // (nx-1, 0, k)
      msgData[idx++] = domain->fx(nodeIdx);
      msgData[idx++] = domain->fy(nodeIdx);
      msgData[idx++] = domain->fz(nodeIdx);
    }
    break;

  case EDGE_XI_P_ETA_P:
    // Edge along xi direction at eta_max, zeta varies
    for (Index_t k = 0; k < nz; ++k)
    {
      Index_t nodeIdx = k * ny * nx + (ny - 1) * nx + (nx - 1); // (nx-1, ny-1, k)
      msgData[idx++] = domain->fx(nodeIdx);
      msgData[idx++] = domain->fy(nodeIdx);
      msgData[idx++] = domain->fz(nodeIdx);
    }
    break;

  case EDGE_ETA_M_ZETA_M:
    // Edge along eta direction at xi varies, zeta_min
    for (Index_t i = 0; i < nx; ++i)
    {
      Index_t nodeIdx = 0 * ny * nx + 0 * nx + i; // (i, 0, 0)
      msgData[idx++] = domain->fx(nodeIdx);
      msgData[idx++] = domain->fy(nodeIdx);
      msgData[idx++] = domain->fz(nodeIdx);
    }
    break;

  case EDGE_ETA_M_ZETA_P:
    // Edge along eta direction at xi varies, zeta_max
    for (Index_t i = 0; i < nx; ++i)
    {
      Index_t nodeIdx = (nz - 1) * ny * nx + 0 * nx + i; // (i, 0, nz-1)
      msgData[idx++] = domain->fx(nodeIdx);
      msgData[idx++] = domain->fy(nodeIdx);
      msgData[idx++] = domain->fz(nodeIdx);
    }
    break;

  case EDGE_ETA_P_ZETA_M:
    // Edge along eta direction at xi varies, zeta_min
    for (Index_t i = 0; i < nx; ++i)
    {
      Index_t nodeIdx = 0 * ny * nx + (ny - 1) * nx + i; // (i, ny-1, 0)
      msgData[idx++] = domain->fx(nodeIdx);
      msgData[idx++] = domain->fy(nodeIdx);
      msgData[idx++] = domain->fz(nodeIdx);
    }
    break;

  case EDGE_ETA_P_ZETA_P:
    // Edge along eta direction at xi varies, zeta_max
    for (Index_t i = 0; i < nx; ++i)
    {
      Index_t nodeIdx = (nz - 1) * ny * nx + (ny - 1) * nx + i; // (i, ny-1, nz-1)
      msgData[idx++] = domain->fx(nodeIdx);
      msgData[idx++] = domain->fy(nodeIdx);
      msgData[idx++] = domain->fz(nodeIdx);
    }
    break;
  }
}

// Helper function to pack corner data
void LuleshChare::packCornerData(BoundaryMsg *msg, int cornerId)
{
  Index_t nx = domain->sizeX();
  Index_t ny = domain->sizeY();
  Index_t nz = domain->sizeZ();

  double *msgData = msg->data;
  Index_t nodeIdx = 0;

  switch (cornerId)
  {
  case CORNER_XI_M_ETA_M_ZETA_M:
    nodeIdx = 0; // (0, 0, 0)
    break;
  case CORNER_XI_M_ETA_M_ZETA_P:
    nodeIdx = (nz - 1) * ny * nx; // (0, 0, nz-1)
    break;
  case CORNER_XI_M_ETA_P_ZETA_M:
    nodeIdx = (ny - 1) * nx; // (0, ny-1, 0)
    break;
  case CORNER_XI_M_ETA_P_ZETA_P:
    nodeIdx = (nz - 1) * ny * nx + (ny - 1) * nx; // (0, ny-1, nz-1)
    break;
  case CORNER_XI_P_ETA_M_ZETA_M:
    nodeIdx = nx - 1; // (nx-1, 0, 0)
    break;
  case CORNER_XI_P_ETA_M_ZETA_P:
    nodeIdx = (nz - 1) * ny * nx + nx - 1; // (nx-1, 0, nz-1)
    break;
  case CORNER_XI_P_ETA_P_ZETA_M:
    nodeIdx = (ny - 1) * nx + nx - 1; // (nx-1, ny-1, 0)
    break;
  case CORNER_XI_P_ETA_P_ZETA_P:
    nodeIdx = (nz - 1) * ny * nx + (ny - 1) * nx + nx - 1; // (nx-1, ny-1, nz-1)
    break;
  }

  msgData[0] = domain->fx(nodeIdx);
  msgData[1] = domain->fy(nodeIdx);
  msgData[2] = domain->fz(nodeIdx);
}

// Helper function to unpack edge data
void LuleshChare::unpackEdgeData(BoundaryMsg *msg)
{
  // Implementation similar to the old Charm++ version
  // Apply received edge forces to ghost boundaries
  double *msgData = msg->data;
  int edgeId = msg->faceId;

  // Add forces to the appropriate ghost boundary arrays
  // This follows the same pattern as processNodeGhosts in the old implementation
  switch (edgeId)
  {
  case EDGE_XI_M_ETA_M:
  case EDGE_XI_M_ETA_P:
  case EDGE_XI_P_ETA_M:
  case EDGE_XI_P_ETA_P:
  case EDGE_ETA_M_ZETA_M:
  case EDGE_ETA_M_ZETA_P:
  case EDGE_ETA_P_ZETA_M:
  case EDGE_ETA_P_ZETA_P:
    // Process edge data by adding to nodal forces
    // Implementation details depend on ghost boundary structure
    break;
  }
}

// Helper function to unpack corner data
void LuleshChare::unpackCornerData(BoundaryMsg *msg)
{
  // Implementation similar to the old Charm++ version
  // Apply received corner forces to ghost boundaries
  double *msgData = msg->data;
  int cornerId = msg->faceId;

  // Add forces to the appropriate corner node
  // This follows the same pattern as processNodeGhosts in the old implementation
  switch (cornerId)
  {
  case CORNER_XI_M_ETA_M_ZETA_M:
  case CORNER_XI_M_ETA_M_ZETA_P:
  case CORNER_XI_M_ETA_P_ZETA_M:
  case CORNER_XI_M_ETA_P_ZETA_P:
  case CORNER_XI_P_ETA_M_ZETA_M:
  case CORNER_XI_P_ETA_M_ZETA_P:
  case CORNER_XI_P_ETA_P_ZETA_M:
  case CORNER_XI_P_ETA_P_ZETA_P:
    // Process corner data by adding to nodal forces
    // Implementation details depend on ghost boundary structure
    break;
  }
=======
>>>>>>> Stashed changes
}

void LuleshChare::checkBoundaryCompletion()
{
  if (pendingBoundaryMsgs == 0)
  {
    boundaryExchangeComplete();
  }
}

void LuleshChare::boundaryExchangeComplete()
{
<<<<<<< Updated upstream
  CkPrintf("[ALWAYS] Chare (%d,%d,%d): Starting boundaryExchangeComplete\n",
           thisIndex.x, thisIndex.y, thisIndex.z);

  // Continue with Lagrangian computation
  CalcAccelerationForNodes(*domain, domain->numNode());
  ApplyAccelerationBoundaryConditionsForNodes(*domain);

  const Real_t delt = domain->deltatime();
  Real_t u_cut = domain->u_cut();

  CalcVelocityForNodes(*domain, delt, u_cut, domain->numNode());
  CalcPositionForNodes(*domain, delt, domain->numNode());

=======
  // Continue with Lagrangian computation
  CalcAccelerationForNodes(*domain, domain->numNode());
  ApplyAccelerationBoundaryConditionsForNodes(*domain);

  const Real_t delt = domain->deltatime();
  Real_t u_cut = domain->u_cut();

  CalcVelocityForNodes(*domain, delt, u_cut, domain->numNode());
  CalcPositionForNodes(*domain, delt, domain->numNode());

>>>>>>> Stashed changes
  // Continue with element calculations
  lagrangeElements();
}

void LuleshChare::lagrangeElements()
{
<<<<<<< Updated upstream
  // Perform element-based calculations
  LagrangeElements(*domain, domain->numElem());

  // Calculate time constraints
  calcTimeConstraints();
=======
  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] lagrangeElements: cycle=%d, dt=%.6e\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->cycle(), domain->deltatime());
  }
  // Perform element-based calculations
  LagrangeElements(*domain, domain->numElem());
}

void LuleshChare::timeIncrement()
{
  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] timeIncrement: cycle=%d, dt=%.6e\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->cycle(), domain->deltatime());
  }
  // Perform timestep increment like MPI version
  TimeIncrement(*domain);
>>>>>>> Stashed changes
}

void LuleshChare::calcTimeConstraints()
{
<<<<<<< Updated upstream
=======
  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] calcTimeConstraints: cycle=%d, time=%.6e, old dt=%.6e\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->cycle(), domain->time(), domain->deltatime());
  }
>>>>>>> Stashed changes
  // Calculate local time constraints
  domain->dtcourant() = 1.0e+20;
  domain->dthydro() = 1.0e+20;

<<<<<<< Updated upstream
  for (Index_t r = 0; r < domain->numReg(); ++r)
  {
    CalcCourantConstraintForElems(*domain, domain->regElemSize(r),
                                  domain->regElemlist(r),
                                  domain->qqc(),
                                  domain->dtcourant());

    CalcHydroConstraintForElems(*domain, domain->regElemSize(r),
                                domain->regElemlist(r),
                                domain->dvovmax(),
                                domain->dthydro());
  }

  // Contribute to global reduction
  ReductionMsg *msg = new ReductionMsg(domain->dtcourant(), domain->dthydro(),
                                       0.0, thisIndex.x);
  contribute(sizeof(ReductionMsg), msg, CkReduction::min_double,
             CkCallback(CkIndex_Main::reductionComplete(NULL), mainProxy));

  // Use contribution instead of direct call for proper synchronization
  contribute(CkCallback(CkIndex_Main::timeStepComplete(), mainProxy));
=======
  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] Processing %d regions\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->numReg());
  }

  for (Index_t r = 0; r < domain->numReg(); ++r)
  {
    if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
    {
      CkPrintf("CHARM++ [%d,%d,%d] Region %d has %d elements\n",
               thisIndex.x, thisIndex.y, thisIndex.z, r, domain->regElemSize(r));
    }

    CalcCourantConstraintForElems(*domain, domain->regElemSize(r),
                                  domain->regElemlist(r),
                                  domain->qqc(),
                                  domain->dtcourant());

    CalcHydroConstraintForElems(*domain, domain->regElemSize(r),
                                domain->regElemlist(r),
                                domain->dvovmax(),
                                domain->dthydro());

    if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
    {
      CkPrintf("CHARM++ [%d,%d,%d] After region %d: dtcourant=%.6e, dthydro=%.6e\n",
               thisIndex.x, thisIndex.y, thisIndex.z, r, domain->dtcourant(), domain->dthydro());
    }
  }

  // OLD REDUCTION PATH - DISABLED FOR SDAG
  // Contribute to global reduction
  // ReductionMsg *msg = new ReductionMsg(domain->dtcourant(), domain->dthydro(),
  //                                      0.0, thisIndex.x);
  // contribute(sizeof(ReductionMsg), msg, CkReduction::min_double,
  //            CkCallback(CkIndex_Main::reductionComplete(NULL), mainProxy));

  // Calculate global minimum of the constraints as in LULESH 2.0
  Real_t gnewdt = Real_t(1.0e+20);
  if (domain->dtcourant() < gnewdt)
  {
    gnewdt = domain->dtcourant() / Real_t(2.0);
  }
  if (domain->dthydro() < gnewdt)
  {
    gnewdt = domain->dthydro() * Real_t(2.0) / Real_t(3.0);
  }

  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] Contributing gnewdt=%.6e (dtcourant=%.6e, dthydro=%.6e)\n",
             thisIndex.x, thisIndex.y, thisIndex.z, gnewdt, domain->dtcourant(), domain->dthydro());
  }

  // Contribute to SDAG reduction
  contribute(sizeof(Real_t), &gnewdt, min_real);
>>>>>>> Stashed changes
}

void LuleshChare::posVelSyncComplete()
{
  // Handle position/velocity synchronization completion
}

void LuleshChare::monoqSyncComplete()
{
  // Handle monotonic Q synchronization completion
}

void LuleshChare::contributeReduction(ReductionMsg *msg)
{
  // Handle reduction contributions
  delete msg;
}

void LuleshChare::terminate()
{
  // Clean up and terminate
  delete domain;
  domain = nullptr;
}

// SDAG method implementations
void LuleshChare::doTimeStep()
{
  // Debug: Print iteration and chare info
  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] Iteration %d: Starting timestep\n",
             thisIndex.x, thisIndex.y, thisIndex.z, iterations);
<<<<<<< Updated upstream
    CkPrintf("CHARM++ [%d,%d,%d] Initial: time=%.6e, dt=%.6e\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->time(), domain->deltatime());
    CkPrintf("CHARM++ [%d,%d,%d] Initial: elem0 vol=%.6e, numElem=%d\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->v(0), domain->numElem());
  }

  // Increment time
  TimeIncrement(*domain);

  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] After TimeIncrement: dt=%.6e\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->deltatime());
  }

  // Calculate nodal forces
  const Real_t delt = domain->deltatime();
  Real_t u_cut = domain->u_cut();
  
  // Debug: Print some key domain state before force calculation
  CkPrintf("[ALWAYS] Chare (%d,%d,%d): ITER %d - Before CalcForceForNodes: node0 pos=(%.6e,%.6e,%.6e) vel=(%.6e,%.6e,%.6e)\n",
           thisIndex.x, thisIndex.y, thisIndex.z, iterations + 1,
           domain->x(0), domain->y(0), domain->z(0),
           domain->xd(0), domain->yd(0), domain->zd(0));
  CkPrintf("[ALWAYS] Chare (%d,%d,%d): ITER %d - Before CalcForceForNodes: node1 pos=(%.6e,%.6e,%.6e) vel=(%.6e,%.6e,%.6e)\n",
           thisIndex.x, thisIndex.y, thisIndex.z, iterations + 1,
           domain->x(1), domain->y(1), domain->z(1),
           domain->xd(1), domain->yd(1), domain->zd(1));
  
  CalcForceForNodes(*domain);
  
  // Debug: Print force result
  CkPrintf("[ALWAYS] Chare (%d,%d,%d): ITER %d - After CalcForceForNodes: node0 force=(%.6e,%.6e,%.6e)\n",
           thisIndex.x, thisIndex.y, thisIndex.z, iterations + 1,
           domain->fx(0), domain->fy(0), domain->fz(0));
  
  // NOTE: In single chare case (tp=1), boundary communication is not needed
  // but we call it anyway to match the MPI version structure
  CkPrintf("[ALWAYS] Chare (%d,%d,%d): About to call sendBoundaryData after force calculation\n",
           thisIndex.x, thisIndex.y, thisIndex.z);
  
  // For single chare case, we can proceed immediately since no boundary exchange needed
  // This matches the MPI behavior for single rank
  if (tp == 1) {
    CkPrintf("[ALWAYS] Chare (%d,%d,%d): Single chare - proceeding with remaining computation\n",
             thisIndex.x, thisIndex.y, thisIndex.z);
    // Continue with acceleration, velocity, position calculations
    CalcAccelerationForNodes(*domain, domain->numNode());
    ApplyAccelerationBoundaryConditionsForNodes(*domain);
    CalcVelocityForNodes(*domain, delt, u_cut, domain->numNode());
    CalcPositionForNodes(*domain, delt, domain->numNode());
  } else {
    // Multi-chare case would need actual boundary communication here
    // For now, just continue (this is the bug - no boundary exchange!)
    CalcAccelerationForNodes(*domain, domain->numNode());
    ApplyAccelerationBoundaryConditionsForNodes(*domain);
    CalcVelocityForNodes(*domain, delt, u_cut, domain->numNode());
    CalcPositionForNodes(*domain, delt, domain->numNode());
  }

  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("ITER %d: force=(%.8e,%.8e,%.8e) p=%.8e q=%.8e vol=%.8e time=%.8e dt=%.8e\n",
             domain->cycle(), domain->fx(0), domain->fy(0), domain->fz(0),
             domain->p(0), domain->q(0), domain->v(0), domain->time(), delt);
  }

  // Calculate element quantities (like MPI LagrangeLeapFrog)
  LagrangeElements(*domain, domain->numElem());

  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] After LagrangeElements: elem0 vol=%.6e\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->v(0));
    CkPrintf("CHARM++ [%d,%d,%d] After LagrangeElements: elem0 p=%.6e, q=%.6e\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->p(0), domain->q(0));
  }

  // Calculate time step constraints (like MPI CalcTimeConstraintsForElems)
  domain->dtcourant() = 1.0e+20;
  domain->dthydro() = 1.0e+20;

  for (Index_t r = 0; r < domain->numReg(); r++)
  {
    if (domain->regElemSize(r) != 0)
    {
      CalcCourantConstraintForElems(*domain, domain->regElemSize(r),
                                    domain->regElemlist(r),
                                    domain->qqc(),
                                    domain->dtcourant());

      CalcHydroConstraintForElems(*domain, domain->regElemSize(r),
                                  domain->regElemlist(r),
                                  domain->dvovmax(),
                                  domain->dthydro());
    }
  }

  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    Real_t dtcourant = domain->dtcourant();
    Real_t dthydro = domain->dthydro();
    CkPrintf("CHARM++ [%d,%d,%d] After CalcTimeConstraints: dtcourant=%.6e, dthydro=%.6e\n",
             thisIndex.x, thisIndex.y, thisIndex.z, dtcourant, dthydro);
    CkPrintf("CHARM++ [%d,%d,%d] End timestep: time=%.6e, dt=%.6e\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->time(), domain->deltatime());
  }

  // Contribute to SDAG reduction - reduction client will handle the callback
  contribute(sizeof(Real_t), NULL, CkReduction::nop);
=======
    // CkPrintf("CHARM++ [%d,%d,%d] Initial: time=%.6e, dt=%.6e, p=%.6e\n",
    //          thisIndex.x, thisIndex.y, thisIndex.z, domain->time(), domain->deltatime(), domain->p(0));
    // CkPrintf("CHARM++ [%d,%d,%d] Initial: elem0 vol=%.6e, numElem=%d\n",
    //          thisIndex.x, thisIndex.y, thisIndex.z, domain->v(0), domain->numElem());
  }

  // Increment time
  TimeIncrement(*domain);

  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    // CkPrintf("CHARM++ [%d,%d,%d] After TimeIncrement: dt=%.6e\n",
    //          thisIndex.x, thisIndex.y, thisIndex.z, domain->deltatime());
  }

  // Calculate nodal forces, accelerations, velocities, positions (like MPI LagrangeNodal)
  const Real_t delt = domain->deltatime();
  Real_t u_cut = domain->u_cut();

  CalcForceForNodes(*domain);
  CalcAccelerationForNodes(*domain, domain->numNode());
  ApplyAccelerationBoundaryConditionsForNodes(*domain);

  CalcVelocityForNodes(*domain, delt, u_cut, domain->numNode());
  CalcPositionForNodes(*domain, delt, domain->numNode());

  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("ITER %d: force=(%.8e,%.8e,%.8e) p=%.8e q=%.8e vol=%.8e time=%.8e dt=%.8e\n",
             domain->cycle(), domain->fx(0), domain->fy(0), domain->fz(0),
             domain->p(0), domain->q(0), domain->v(0), domain->time(), delt);
  }

  // Calculate element quantities (like MPI LagrangeLeapFrog)
  LagrangeElements(*domain, domain->numElem());

  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    // CkPrintf("CHARM++ [%d,%d,%d] After LagrangeElements: elem0 vol=%.6e\n",
    //          thisIndex.x, thisIndex.y, thisIndex.z, domain->v(0));
    // CkPrintf("CHARM++ [%d,%d,%d] After LagrangeElements: elem0 p=%.6e, q=%.6e\n",
    //          thisIndex.x, thisIndex.y, thisIndex.z, domain->p(0), domain->q(0));
  }

  // Calculate time step constraints (like MPI CalcTimeConstraintsForElems)
  domain->dtcourant() = 1.0e+20;
  domain->dthydro() = 1.0e+20;

  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] About to calculate constraints for %d regions\n",
             thisIndex.x, thisIndex.y, thisIndex.z, domain->numReg());
  }

  for (Index_t r = 0; r < domain->numReg(); r++)
  {
    if (domain->regElemSize(r) != 0)
    {
      if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
      {
        CkPrintf("CHARM++ [%d,%d,%d] Processing region %d (size=%d)\n",
                 thisIndex.x, thisIndex.y, thisIndex.z, r, domain->regElemSize(r));
      }

      CalcCourantConstraintForElems(*domain, domain->regElemSize(r),
                                    domain->regElemlist(r),
                                    domain->qqc(),
                                    domain->dtcourant());

      CalcHydroConstraintForElems(*domain, domain->regElemSize(r),
                                  domain->regElemlist(r),
                                  domain->dvovmax(),
                                  domain->dthydro());

      if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
      {
        CkPrintf("CHARM++ [%d,%d,%d] Finished region %d, dtcourant=%.6e, dthydro=%.6e\n",
                 thisIndex.x, thisIndex.y, thisIndex.z, r, domain->dtcourant(), domain->dthydro());
      }
    }
  }

  // Check termination condition like MPI version
  if (domain->time() >= domain->stoptime())
  {
    simulationComplete = true;
    if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
    {
      CkPrintf("CHARM++ [%d,%d,%d] Reached target time %.6e, stopping simulation\n",
               thisIndex.x, thisIndex.y, thisIndex.z, domain->stoptime());
    }
  }

  // Calculate local timestep constraints following LULESH 2.0 logic
  Real_t gnewdt = Real_t(1.0e+20);
  if (domain->dtcourant() < gnewdt)
  {
    gnewdt = domain->dtcourant() / Real_t(2.0);
  }
  if (domain->dthydro() < gnewdt)
  {
    gnewdt = domain->dthydro() * Real_t(2.0) / Real_t(3.0);
  }

  // Contribute local timestep constraints to global min reduction
  if (thisIndex.x == 0 && thisIndex.y == 0 && thisIndex.z == 0)
  {
    CkPrintf("CHARM++ [%d,%d,%d] Contributing gnewdt=%.6e (dtcourant=%.6e, dthydro=%.6e)\n",
             thisIndex.x, thisIndex.y, thisIndex.z, gnewdt, domain->dtcourant(), domain->dthydro());
  }
  contribute(sizeof(Real_t), &gnewdt, min_real);
>>>>>>> Stashed changes
}

// allReduceDone is auto-generated by SDAG

void LuleshChare::startTimeStep()
{
  // This method can be used to start individual timesteps if needed
  // For now, it's not used in the SDAG flow
}

// Note: updateTimeIncrement(double dt) is auto-generated by SDAG as a reduction target
// The SDAG pattern handles the timestep coordination automatically
#include "lulesh.def.h"
