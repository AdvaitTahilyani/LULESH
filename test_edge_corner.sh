#!/bin/bash

# Test script to compare MPI and Charm++ versions with edge/corner communications
# This script will build and run both versions with debug output enabled

echo "==============================================="
echo "LULESH Edge/Corner Communication Test Script"
echo "==============================================="

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Test parameters
NX=4           # Problem size (4x4x4 = 64 elements per chare)
ITERATIONS=3   # Number of iterations to run
TP=2           # Processor topology (2x2x2 = 8 total processors/chares)

echo -e "${YELLOW}Test Configuration:${NC}"
echo "  Problem size: ${NX}^3 per domain"
echo "  Iterations: ${ITERATIONS}"
echo "  Topology: ${TP}x${TP}x${TP} = $((TP*TP*TP)) domains"
echo ""

# Create output directory for test results
mkdir -p test_results
cd test_results

echo -e "${YELLOW}Building MPI Version...${NC}"
cd ../Lulesh__2.0
make clean
make CXXFLAGS="-DLULESH_DEBUG=1 -DUSE_MPI=1 -O2" 2>&1 | tee ../test_results/mpi_build.log

if [ $? -eq 0 ]; then
    echo -e "${GREEN}MPI version built successfully${NC}"
else
    echo -e "${RED}MPI version build failed${NC}"
    exit 1
fi

echo ""
echo -e "${YELLOW}Running MPI Version...${NC}"
mpirun -np $((TP*TP*TP)) ./lulesh2.0 -s $NX -i $ITERATIONS 2>&1 | tee ../test_results/mpi_run.log
cd ..

echo ""
echo -e "${YELLOW}Building Charm++ Version...${NC}"
# First generate the Charm++ interface files
charmc lulesh.ci 2>&1 | tee test_results/charm_ci.log

if [ $? -eq 0 ]; then
    echo -e "${GREEN}Charm++ interface files generated${NC}"
else
    echo -e "${RED}Charm++ interface generation failed${NC}"
    exit 1
fi

# Compile the Charm++ version
make clean
make CXXFLAGS="-DLULESH_DEBUG=1" 2>&1 | tee test_results/charm_build.log

if [ $? -eq 0 ]; then
    echo -e "${GREEN}Charm++ version built successfully${NC}"
else
    echo -e "${RED}Charm++ version build failed${NC}"
    exit 1
fi

echo ""
echo -e "${YELLOW}Running Charm++ Version...${NC}"
./charmrun +p$((TP*TP*TP)) ./lulesh -nx $NX -its $ITERATIONS 2>&1 | tee test_results/charm_run.log

echo ""
echo -e "${YELLOW}Test Results Analysis${NC}"
echo "=============================="

# Analyze communication patterns
echo "MPI Edge Communications:"
grep "Edge recv" test_results/mpi_run.log | wc -l | xargs echo "  Total edge communications detected:"

echo ""
echo "MPI Corner Communications:"
grep "Corner recv" test_results/mpi_run.log | wc -l | xargs echo "  Total corner communications detected:"

echo ""
echo "Charm++ Edge Communications:"
grep "Received edge data" test_results/charm_run.log | wc -l | xargs echo "  Total edge communications detected:"

echo ""
echo "Charm++ Corner Communications:"
grep "Received corner data" test_results/charm_run.log | wc -l | xargs echo "  Total corner communications detected:"

echo ""
echo -e "${YELLOW}Detailed Communication Logs:${NC}"
echo "MPI version log: test_results/mpi_run.log"
echo "Charm++ version log: test_results/charm_run.log"

# Check for errors
if grep -i "error" test_results/mpi_run.log > /dev/null; then
    echo -e "${RED}Warning: Errors detected in MPI run${NC}"
fi

if grep -i "error" test_results/charm_run.log > /dev/null; then
    echo -e "${RED}Warning: Errors detected in Charm++ run${NC}"
fi

echo ""
echo -e "${GREEN}Testing complete!${NC}"
echo "Check the log files in test_results/ for detailed communication patterns."