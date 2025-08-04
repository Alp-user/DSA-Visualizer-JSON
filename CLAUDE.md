# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

- **Build**: `make` or `make all`
- **Clean**: `make clean` 
- **Rebuild**: `make rebuild` (clean + build)
- **Help**: `make help`

The project uses a Makefile build system with C++20 and C99 standards. Build output goes to `build/` directory, final executable is `program`.

## Code Architecture

This is a C++ JSON converter system for tracking and comparing data structure changes over time. The architecture consists of:

### Core Components

- **JsonManager** (`json_converter.hpp`): Static class managing JSON serialization of graph data structures, node tracking, and listener management
- **AbstractNode** (`interface.hpp`): Base class for graph nodes with virtual methods for stringification and neighbor traversal
- **Listener** (`interface.hpp`): Manages graph change detection by comparing current graph state with previous snapshots
- **graph** (`dsas.hpp`): Core graph data structure with node/edge management and comparison algorithms

### Key Design Patterns

- **Graph Traversal**: Uses BFS for graph exploration in `user_to_graph()` and `user_graph_comparision()`
- **Change Detection**: Multi-threaded comparison system using separate threads for node and edge diff calculation
- **JSON Structure**: Organized with "specifiers", "nodes", "bases", and "diffs" sections for tracking graph evolution
- **Template-based Nodes**: Main example uses `NodeA<T>` template for binary tree structures

### Threading Model

The system uses `std::thread` for concurrent graph comparison operations:
- Thread 1: Node comparison (`compare_graph_nodes`)
- Thread 2: Edge comparison (`compare_graph_edges`)

### Memory Management

- Manual memory management with raw pointers
- Move semantics for string parameters
- Static global tracking with `AbstractNode::global_id` and `JsonManager::total_listeners`

## Code Style (from CRUSH.md)

- **Standards**: C++20 for .cpp files, C99 for .c files
- **Naming**: PascalCase for classes, snake_case for functions/variables, UPPER_CASE for constants
- **Includes**: Headers in `include/` with `.hpp`, sources in `src/` with `.cpp`
- **Dependencies**: nlohmann/json library, OpenGL/GLFW for linking
- **Formatting**: 2-space indentation, braces on same line