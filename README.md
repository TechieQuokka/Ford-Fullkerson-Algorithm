# Ford-Fulkerson Algorithm Implementation

A modularized C implementation of the Ford-Fulkerson algorithm for solving maximum flow problems in networks. This project demonstrates clean software architecture, efficient algorithms, and comprehensive testing.

## Features

- **Modular Design**: Separated into distinct modules (Graph, Path, FlowNetwork, Utils)
- **Multiple Search Algorithms**: BFS (Edmonds-Karp), DFS, and shortest path variants
- **Memory Efficient**: Uses adjacency lists and memory pooling
- **Comprehensive Testing**: Unit tests for all modules
- **Performance Analysis**: Built-in benchmarking and statistics
- **File I/O Support**: Load networks from files and save results
- **Interactive Mode**: Command-line interface for experimentation

## Project Structure

```
Ford-Fullkerson-Algorithm/
├── src/                    # Source code
│   ├── utils.h/.c         # Utility functions and data structures
│   ├── graph.h/.c         # Graph representation and operations
│   ├── path.h/.c          # Path finding algorithms
│   ├── flow_network.h/.c  # Ford-Fulkerson implementation
│   └── main.c             # Main program with CLI
├── tests/                 # Test files
│   └── test_main.c        # Comprehensive test suite
├── examples/              # Example input files (generated)
├── docs/                  # Documentation
│   ├── architecture.md    # System architecture design
│   └── paper.md          # Academic paper
├── Makefile              # Build configuration
└── README.md             # This file
```

## Building

### Prerequisites
- GCC compiler (C99 standard)
- Make utility
- (Optional) Valgrind for memory checking

### Quick Start
```bash
# Build the program
make

# Run demonstration
make demo

# Run interactive mode
make interactive

# Run benchmarks
make benchmark

# Run tests
make test && make run-tests

# Create example files and test them
make test-examples
```

### Build Options
```bash
make all          # Build main executable
make debug        # Build with debug flags
make test         # Build test executable
make clean        # Remove build files
make help         # Show all available targets
```

## Usage

### Command Line Options
```bash
./bin/ford_fulkerson [OPTIONS]

OPTIONS:
  -h, --help          Show help message
  -d, --demo          Run demonstration with sample networks
  -i, --interactive   Run interactive mode
  -f, --file FILE     Load network from file
  -b, --benchmark     Run performance benchmarks
```

### File Format
Input files should follow this format:
```
vertices edges source sink
from1 to1 capacity1
from2 to2 capacity2
...
```

Example:
```
4 5 0 3
0 1 20
0 2 10
1 3 10
2 3 20
1 2 5
```

### Interactive Mode
```bash
make interactive
```
Allows you to:
- Create networks by specifying vertices and edges
- Choose different search algorithms
- View detailed results and flow states
- Save results to files

### Example Usage
```bash
# Run demo
./bin/ford_fulkerson --demo

# Load from file
./bin/ford_fulkerson --file examples/complex.txt

# Interactive mode
./bin/ford_fulkerson --interactive

# Benchmarks
./bin/ford_fulkerson --benchmark
```

## Algorithm Details

### Ford-Fulkerson Method
1. Initialize all flows to 0
2. While there exists an augmenting path from source to sink:
   - Find the path using BFS, DFS, or other search method
   - Calculate bottleneck capacity along the path
   - Augment flow along the path
   - Update residual graph
3. Return maximum flow

### Search Algorithms
- **BFS (Breadth-First Search)**: Implements Edmonds-Karp algorithm with O(VE²) time complexity
- **DFS (Depth-First Search)**: Classic Ford-Fulkerson with potentially exponential time
- **Shortest Path**: Prioritizes shortest augmenting paths

### Data Structures
- **Adjacency Lists**: Memory-efficient graph representation
- **Reverse Edges**: O(1) access to reverse edges for flow updates
- **Memory Pools**: Optimized memory allocation for frequent operations
- **Queues**: BFS implementation with dynamic sizing

## Testing

### Test Coverage
- Unit tests for all modules
- Integration tests for complete algorithm
- Edge cases and error conditions
- Memory leak detection (with Valgrind)

### Running Tests
```bash
# Build and run all tests
make test && make run-tests

# Run with memory checking
make valgrind

# Test with example files
make test-examples
```

### Test Results
The test suite includes 13 comprehensive tests covering:
- Utility functions (queue, error handling)
- Graph operations (creation, edge management, connectivity)
- Path finding (BFS, DFS, bottleneck calculation)
- Flow network (creation, algorithm correctness, validation)
- Algorithm variants (different search methods)

## Performance

### Complexity Analysis
- **Time**: O(E × max_flow) for Ford-Fulkerson, O(VE²) for Edmonds-Karp
- **Space**: O(V + E) for adjacency list representation

### Benchmarks
Run `make benchmark` to see performance on various graph sizes:
- Memory usage scaling
- Time complexity verification
- Algorithm comparison

### Optimizations
- Cache-friendly memory layout
- Memory pooling for reduced allocation overhead
- Efficient residual graph representation
- Early termination conditions

## Documentation

### Architecture Document
See `docs/architecture.md` for detailed system design including:
- Module breakdown and responsibilities
- Data structure design decisions
- API interfaces and error handling
- Performance optimization strategies

### Academic Paper
See `docs/paper.md` for the complete academic analysis including:
- Literature review and related work
- Detailed implementation methodology
- Experimental results and performance analysis
- Future research directions

## Contributing

### Code Style
- Follow C99 standard
- Use clear, descriptive variable names
- Include comprehensive comments
- Maintain consistent indentation (4 spaces)

### Adding Features
1. Create unit tests first
2. Implement feature in appropriate module
3. Update documentation
4. Run full test suite
5. Update benchmarks if needed

### Reporting Issues
- Include system information
- Provide minimal reproduction case
- Run with debug build for detailed error messages

## License

This project is provided for educational and research purposes. Feel free to use and modify for academic work, but please provide appropriate attribution.

## Acknowledgments

- Based on the classic Ford-Fulkerson algorithm by L.R. Ford Jr. and D.R. Fulkerson (1956)
- Edmonds-Karp improvement by Jack Edmonds and Richard Karp (1972)
- Implementation inspired by CLRS "Introduction to Algorithms"

## Contact

For questions, suggestions, or collaboration opportunities, please open an issue in the repository.

---

*This implementation serves as both a practical tool for maximum flow computation and an educational resource for understanding network flow algorithms and modular C programming.*