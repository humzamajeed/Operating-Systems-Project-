# Memory Allocation Algorithms Simulator

A comprehensive C++ implementation demonstrating three fundamental memory allocation algorithms used in operating systems: First Fit, Best Fit, and Worst Fit. This project provides an interactive simulation environment where users can compare the performance of different allocation strategies by analyzing internal fragmentation, external fragmentation, and allocation success rates. Perfect for understanding how operating systems manage memory allocation and the trade-offs between different algorithmic approaches.

## 📋 Table of Contents

- [Overview](#overview)
- [Technologies Used](#technologies-used)
- [Features](#features)
- [Project Structure](#project-structure)
- [Compilation & Execution](#compilation--execution)
- [Usage](#usage)
- [Algorithms Explained](#algorithms-explained)
- [Output Metrics](#output-metrics)
- [Code Quality Standards](#code-quality-standards)

## 🎯 Overview

This project simulates memory allocation strategies commonly used in operating systems. It allows users to input memory blocks and processes, then compares how three different algorithms (First Fit, Best Fit, and Worst Fit) allocate memory resources. The program calculates and displays fragmentation metrics, helping users understand the efficiency and trade-offs of each approach.

## 💻 Technologies Used

- **C++** - Core programming language
- **Standard Template Library (STL)** - For string handling and I/O operations
- **Object-Oriented Programming Concepts** - Structured code organization
- **Console I/O** - Interactive user interface

## ✨ Features

- **Three Allocation Algorithms**: First Fit, Best Fit, and Worst Fit
- **Interactive Menu System**: Choose between predefined test data or custom input
- **Comprehensive Metrics**: 
  - Internal fragmentation calculation
  - External fragmentation analysis
  - Allocation success rate
- **Side-by-Side Comparison**: View results of all three algorithms simultaneously
- **Well-Documented Code**: Extensive comments for educational purposes

## 📁 Project Structure

```
Operating-Systems-Project/
│
├── os.cpp              # Main source file containing all algorithms and logic
│   ├── displayResults()    # Function to display allocation results and metrics
│   ├── firstFit()          # First Fit algorithm implementation
│   ├── bestFit()           # Best Fit algorithm implementation
│   ├── worstFit()          # Worst Fit algorithm implementation
│   └── main()              # Entry point with menu-driven interface
│
└── README.md           # Project documentation (this file)
```

### File Descriptions

- **os.cpp**: Contains the complete implementation of the memory allocation simulator, including all three algorithms, result display functionality, and the main program loop with user interface.

## 🔨 Compilation & Execution

### Prerequisites
- C++ compiler (GCC, Clang, or MSVC)
- Standard C++ library support

### Compilation

**On Linux/macOS:**
```bash
g++ -o memory_allocator os.cpp
```

**On Windows (using MinGW or MSVC):**
```bash
g++ -o memory_allocator.exe os.cpp
```

### Execution

**On Linux/macOS:**
```bash
./memory_allocator
```

**On Windows:**
```bash
memory_allocator.exe
```

## 🚀 Usage

1. **Run the program** using the commands above
2. **Choose an option** from the menu:
   - **Option 1**: Use predefined test data (5 blocks, 4 processes)
   - **Option 2**: Enter custom memory blocks and processes
   - **Option 3**: Exit the program
3. **View results** for all three algorithms:
   - Allocation details for each process
   - Internal fragmentation (waste within allocated blocks)
   - External fragmentation (unused blocks)
   - Success rate (number of processes successfully allocated)

### Example Input

**Predefined Data:**
- Memory Blocks: 100 KB, 500 KB, 200 KB, 300 KB, 600 KB
- Processes: 212 KB, 417 KB, 112 KB, 426 KB

**Custom Input:**
- Enter the number of memory blocks and their sizes
- Enter the number of processes and their sizes

## 🔍 Algorithms Explained

### 1. First Fit
- **Strategy**: Allocates the first available block that is large enough
- **Time Complexity**: O(n × m) where n = processes, m = blocks
- **Advantages**: Fast execution, simple implementation
- **Disadvantages**: May lead to more external fragmentation

### 2. Best Fit
- **Strategy**: Allocates the smallest available block that is large enough
- **Time Complexity**: O(n × m) where n = processes, m = blocks
- **Advantages**: Minimizes internal fragmentation, better space utilization
- **Disadvantages**: Slower than First Fit, may create many small unusable fragments

### 3. Worst Fit
- **Strategy**: Allocates the largest available block that is large enough
- **Time Complexity**: O(n × m) where n = processes, m = blocks
- **Advantages**: Leaves larger free blocks for future allocations
- **Disadvantages**: Higher internal fragmentation, slower execution

## 📊 Output Metrics

The program displays the following metrics for each algorithm:

1. **Process Allocation Table**: Shows which block each process was allocated to
2. **Total Internal Waste**: Sum of remaining space in all allocated blocks
3. **External Fragmentation**: Sum of sizes of completely unused blocks
4. **Success Rate**: Number of successfully allocated processes / Total processes

## 📝 Code Quality Standards

This project adheres to professional coding standards:

- **Descriptive Variable Names**: All variables use meaningful names that clearly indicate their purpose. Avoid generic names like `temp1`, `test`, or single-letter variables where context is unclear.
- **Comprehensive Documentation**: 
  - All functions include detailed docstrings explaining purpose, parameters, and behavior
  - Inline comments explain complex logic and algorithm steps
  - Header comments provide overview of functionality
- **OOP Principles**: While currently implemented procedurally, the code structure supports easy refactoring to object-oriented design with proper class encapsulation
- **Consistent Formatting**: Clean, readable code with proper indentation and spacing

### Future Improvements

When refactoring to OOP standards:
- Create classes for `MemoryAllocator`, `MemoryBlock`, and `Process`
- Ensure all classes have comprehensive docstrings
- Implement proper encapsulation and abstraction
- Use descriptive method and variable names throughout

## 🎓 Educational Value

This project demonstrates:
- Understanding of operating system memory management concepts
- Implementation of classic algorithms
- Code documentation and best practices
- User interface design for educational tools
- Performance analysis and comparison techniques

## 👤 Author

**Humza Majeed**

## 📄 License

This project is created for educational purposes as part of a 5th-semester Operating Systems course.

---

**Note**: This project is part of my academic portfolio and demonstrates proficiency in systems programming, algorithm implementation, and software engineering practices.

