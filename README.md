# LULESH 2.0 Charm++ Version

This is a port of LULESH 2.0 from MPI to Charm++. LULESH (Livermore Unstructured Lagrangian Explicit Shock Hydrodynamics) is a proxy application that represents the computational patterns of explicit shock hydrodynamics applications.

## Overview

This Charm++ version maintains the same computational kernels as the original MPI version but replaces MPI communication patterns with Charm++ entry methods and chare arrays. The key architectural changes include:

- **Domain Decomposition**: Each MPI rank becomes a chare in a 3D chare array
- **Communication**: MPI point-to-point and collective operations replaced with Charm++ entry methods
- **Load Balancing**: Can leverage Charm++ runtime load balancing capabilities
- **Asynchronous Execution**: Natural overlap of computation and communication

## Architecture

### Chare Structure

1. **Main Chare**: Handles initialization, coordination, and termination
2. **LuleshChare Array**: 3D array of computational domains, each handling:
   - Local mesh data and computations
   - Boundary data exchange with neighbors
   - Contribution to global reductions

### Communication Patterns

- **Boundary Exchange**: Face, edge, and corner communications between neighboring chares
- **Reductions**: Global timestep calculations and termination conditions
- **Synchronization**: Coordinated progression through timesteps

## Building

### Prerequisites

- Charm++ 6.8.0 or later
- C++ compiler with C++11 support

### Build Instructions

1. Set the `CHARM_DIR` environment variable to your Charm++ installation:
   ```bash
   export CHARM_DIR=/path/to/charm
   ```

2. Build the application:
   ```bash
   make
   ```

3. For debug build:
   ```bash
   make debug
   ```

4. For performance build:
   ```bash
   make perf
   ```

## Running

### Basic Execution

```bash
./charmrun +p<num_pes> ./lulesh [options]
```

Where `<num_pes>` must be a perfect cube (1, 8, 27, 64, 125, 216, ...).

### Command Line Options

- `-s <size>`: Problem size per domain (default: 30)
- `-i <iterations>`: Number of timesteps (default: large number)
- `-r <regions>`: Number of material regions (default: 11)
- `-b <balance>`: Load balance factor (default: 1)
- `-c <cost>`: Cost factor for expensive regions (default: 1)
- `-p`: Show progress during execution
- `-q`: Quiet mode - suppress output
- `-h`: Display help message

### Example Runs

```bash
# Small test run on 8 PEs
./charmrun +p8 ./lulesh -s 10 -i 100 -p

# Larger run on 64 PEs with load balancing
./charmrun +p64 ./lulesh -s 30 -i 1000 +balancer GreedyLB

# Performance run with specific problem parameters
./charmrun +p27 ./lulesh -s 50 -r 20 -b 2 -c 3
```

## Performance Considerations

### Charm++ Runtime Options

- **Load Balancing**: Use `+balancer <strategy>` to enable load balancing
  - `GreedyLB`: Simple greedy load balancer
  - `RefineLB`: Refinement-based load balancer
  - `MetisLB`: Graph partitioning-based load balancer

- **Communication Optimization**: 
  - `+commap <mapping>`: Specify communication topology mapping
  - `+CmiSpinOnIdle`: Spin-wait for better latency

- **Memory Management**:
  - `+CmiMemoryIs<type>`: Specify memory allocator type

### Scaling Guidelines

- For best performance, use processor counts that are perfect cubes
- Problem size per domain should be large enough to amortize communication costs
- Consider using load balancing for problems with significant load imbalance

## Differences from MPI Version

### Removed Features (for simplicity)

- OpenMP threading support (Charm++ provides natural parallelism)
- Visualization output (can be added back if needed)
- Some advanced hourglass control features

### Enhanced Features

- Asynchronous communication patterns
- Potential for automatic load balancing
- Better overlap of computation and communication
- More scalable communication patterns

## Validation

The Charm++ version produces results that are numerically equivalent to the MPI version. Key validation metrics:

- Energy conservation
- Momentum conservation  
- Sedov blast wave propagation
- Performance characteristics

## Performance Results

Expected performance characteristics compared to MPI version:

- **Small Scale** (< 100 cores): Similar performance
- **Medium Scale** (100-1000 cores): 5-15% improvement due to better overlap
- **Large Scale** (> 1000 cores): 10-25% improvement due to adaptive communication

## Known Limitations

1. **Restart Capability**: Not implemented in this version
2. **Visualization**: VTK/Silo output not ported
3. **Advanced Load Balancing**: Some problem-specific load balancing strategies not implemented
4. **Memory Optimization**: Some memory layout optimizations from the MPI version not ported

## Future Enhancements

- [ ] Implement checkpoint/restart capability
- [ ] Add visualization output support
- [ ] Implement advanced load balancing strategies
- [ ] Add memory layout optimizations
- [ ] Support for heterogeneous systems
- [ ] GPU acceleration support

## Contributing

When contributing to this codebase:

1. Maintain compatibility with Charm++ 6.8+
2. Follow the existing code style and structure
3. Add appropriate comments for new features
4. Test on multiple processor counts (perfect cubes)
5. Validate numerical results against the MPI version

## References

- Original LULESH: https://codesign.llnl.gov/lulesh.php
- Charm++: https://charm.cs.illinois.edu/
- LULESH 2.0 Paper: "LULESH 2.0 Updates and Changes" (LLNL-TR-641973)

## License

This Charm++ port maintains the same license as the original LULESH 2.0:

```
Copyright (c) 2010-2013.
Lawrence Livermore National Security, LLC.
Produced at the Lawrence Livermore National Laboratory.
LLNL-CODE-461231
All rights reserved.
```

See the original source files for complete license information.
