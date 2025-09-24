#!/bin/bash

# Comprehensive testing script for LULESH Charm++ port
# Tests various problem sizes and iteration counts

echo "=== COMPREHENSIVE LULESH CHARM++ TESTING ==="
echo "Date: $(date)"
echo ""

# Test function for Charm++
test_charm() {
    local size=$1
    local iterations=$2
    local description=$3
    
    echo "Testing Charm++: $description (size=$size, iterations=$iterations)"
    echo -n "  Result: "
    
    timeout 30 charmrun +p1 ./lulesh -s $size -i $iterations > /dev/null 2>&1
    local exit_code=$?
    
    if [ $exit_code -eq 0 ]; then
        echo "PASS"
        return 0
    elif [ $exit_code -eq 124 ]; then
        echo "TIMEOUT (>30s)"
        return 1
    else
        echo "FAIL (exit code: $exit_code)"
        return 1
    fi
}

# Test function for MPI (for comparison)
test_mpi() {
    local size=$1
    local iterations=$2
    local description=$3
    
    echo "Testing MPI: $description (size=$size, iterations=$iterations)"
    echo -n "  Result: "
    
    cd Lulesh__2.0
    timeout 30 mpirun -np 1 ./lulesh2.0 -s $size -i $iterations > /dev/null 2>&1
    local exit_code=$?
    cd ..
    
    if [ $exit_code -eq 0 ]; then
        echo "PASS"
        return 0
    elif [ $exit_code -eq 124 ]; then
        echo "TIMEOUT (>30s)"
        return 1
    else
        echo "FAIL (exit code: $exit_code)"
        return 1
    fi
}

# Test performance comparison
test_performance() {
    local size=$1
    local iterations=$2
    
    echo ""
    echo "=== PERFORMANCE COMPARISON: size=$size, iterations=$iterations ==="
    
    # Test Charm++
    echo -n "Charm++ time: "
    local charm_time=$(time (charmrun +p1 ./lulesh -s $size -i $iterations > /dev/null 2>&1) 2>&1 | grep real | awk '{print $2}')
    echo "$charm_time"
    
    # Test MPI
    echo -n "MPI time: "
    cd Lulesh__2.0
    local mpi_time=$(time (mpirun -np 1 ./lulesh2.0 -s $size -i $iterations > /dev/null 2>&1) 2>&1 | grep real | awk '{print $2}')
    echo "$mpi_time"
    cd ..
}

# Ensure MPI version is built
echo "Building MPI version for comparison..."
cd Lulesh__2.0 && make > /dev/null 2>&1 && cd ..

echo ""
echo "=== BASIC FUNCTIONALITY TESTS ==="

# Small problem tests
test_charm 3 2 "Tiny problem (validation)"
test_charm 3 5 "Tiny problem (5 iterations)"
test_charm 3 10 "Tiny problem (10 iterations)"

test_charm 5 2 "Small problem (validation)"
test_charm 5 5 "Small problem (5 iterations)"
test_charm 5 10 "Small problem (10 iterations)"

test_charm 8 2 "Medium-small problem (validation)"
test_charm 8 5 "Medium-small problem (5 iterations)"

echo ""
echo "=== MEDIUM PROBLEM TESTS ==="

test_charm 10 2 "Medium problem (validation)"
test_charm 10 5 "Medium problem (5 iterations)"
test_charm 10 10 "Medium problem (10 iterations)"

test_charm 15 2 "Larger problem (validation)"
test_charm 15 5 "Larger problem (5 iterations)"

echo ""
echo "=== STABILITY TESTS ==="

test_charm 5 20 "Long run (20 iterations)"
test_charm 8 15 "Medium long run (15 iterations)"
test_charm 3 50 "Very long run (50 iterations)"

echo ""
echo "=== MPI COMPARISON TESTS ==="

echo "Running same tests on MPI version for comparison..."

test_mpi 3 2 "Tiny problem (validation)"
test_mpi 5 5 "Small problem (5 iterations)"
test_mpi 8 5 "Medium-small problem (5 iterations)"
test_mpi 10 5 "Medium problem (5 iterations)"

echo ""
echo "=== PERFORMANCE COMPARISON ==="

test_performance 5 5
test_performance 8 5
test_performance 10 5

echo ""
echo "=== NUMERICAL ACCURACY SPOT CHECK ==="

echo "Comparing final results for size=5, iterations=5:"
echo ""

echo "Charm++ output:"
charmrun +p1 ./lulesh -s 5 -i 5 | tail -3

echo ""
echo "MPI output:"
cd Lulesh__2.0
mpirun -np 1 ./lulesh2.0 -s 5 -i 5 | tail -3
cd ..

echo ""
echo "=== COMPREHENSIVE TESTING COMPLETE ==="
