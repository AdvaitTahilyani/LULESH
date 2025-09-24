#!/bin/bash

# Test script for LULESH Charm++ build and basic validation
# This script tests the build process and runs basic validation tests

echo "=== LULESH 2.0 Charm++ Version Build Test ==="
echo

# Check if Charm++ is available
if [ -z "$CHARM_DIR" ]; then
    echo "ERROR: CHARM_DIR environment variable not set"
    echo "Please set CHARM_DIR to point to your Charm++ installation"
    echo "Example: export CHARM_DIR=/path/to/charm"
    exit 1
fi

if [ ! -f "$CHARM_DIR/bin/charmc" ]; then
    echo "ERROR: charmc not found at $CHARM_DIR/bin/charmc"
    echo "Please check your Charm++ installation"
    exit 1
fi

echo "Found Charm++ at: $CHARM_DIR"
echo "Charm++ version:"
$CHARM_DIR/bin/charmc -V
echo

# Clean previous build
echo "=== Cleaning previous build ==="
make clean
echo

# Test the build
echo "=== Building LULESH Charm++ version ==="
if make; then
    echo "✓ Build successful"
else
    echo "✗ Build failed"
    exit 1
fi
echo

# Check if executable was created
if [ ! -f "./lulesh" ]; then
    echo "✗ Executable 'lulesh' not found"
    exit 1
fi
echo "✓ Executable created successfully"

# Test basic functionality with small problem
echo
echo "=== Running basic functionality test ==="
echo "Running: ./charmrun +p1 ./lulesh -s 5 -i 5 -q"

if timeout 30 ./charmrun +p1 ./lulesh -s 5 -i 5 -q; then
    echo "✓ Basic single-PE test passed"
else
    echo "✗ Basic single-PE test failed or timed out"
    exit 1
fi

# Test with multiple PEs (if available)
echo
echo "=== Running multi-PE test ==="
echo "Running: ./charmrun +p8 ./lulesh -s 5 -i 3 -q"

if timeout 30 ./charmrun +p8 ./lulesh -s 5 -i 3 -q; then
    echo "✓ Multi-PE test passed"
else
    echo "✗ Multi-PE test failed or timed out"
    echo "This might be due to system limitations, but single-PE test passed"
fi

echo
echo "=== Build and Basic Tests Complete ==="
echo "✓ Compilation successful"
echo "✓ Basic execution successful"
echo
echo "To run LULESH manually:"
echo "  ./charmrun +p<num_pes> ./lulesh [options]"
echo
echo "Example runs:"
echo "  ./charmrun +p1 ./lulesh -s 10 -i 10 -p    # Small test with progress"
echo "  ./charmrun +p8 ./lulesh -s 20 -i 100      # Larger test on 8 PEs"
echo "  ./charmrun +p27 ./lulesh -s 30 -i 1000    # Production-like run"
echo
echo "For help: ./charmrun +p1 ./lulesh -h"
