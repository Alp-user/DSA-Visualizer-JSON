# CRUSH Configuration

## Build Commands
- **Build**: `make` or `make all`
- **Clean**: `make clean`
- **Rebuild**: `make rebuild`
- **Help**: `make help`

## Code Style Guidelines

### Language Standards
- C++20 standard (`-std=c++20`)
- C99 standard for C files (`-std=c99`)

### Naming Conventions
- Classes: PascalCase (`JsonManager`, `AbstractNode`, `Listener`)
- Functions/methods: snake_case (`add_node`, `user_to_graph`, `compare_graphs`)
- Variables: snake_case (`node_id`, `listener_id`, `current_graph`)
- Constants/Macros: UPPER_CASE (`GRAPH_TREE`, `DELIMETER`)
- Template parameters: single letter (`T`)

### Code Organization
- Headers in `include/` directory with `.hpp` extension
- Source files in `src/` directory with `.cpp` extension
- Include guards: `#ifndef FILENAME_H` / `#define FILENAME_H` / `#endif`
- Use forward declarations in headers when possible

### Dependencies & Libraries
- nlohmann/json for JSON handling (`using namespace nlohmann`)
- Standard library containers: `std::vector`, `std::unordered_map`, `std::string`
- Threading: `std::thread` for concurrent operations
- Use `using` declarations for frequently used types

### Error Handling
- Use `assert()` for debug-time checks
- Prefer RAII and smart pointers when applicable
- Check container bounds and null pointers before access

### Memory Management
- Use move semantics for string parameters (`string&&`)
- Prefer stack allocation over heap when possible
- Manual memory management with `new`/`delete` (consider smart pointers)

### Formatting
- 2-space indentation
- Opening braces on same line for functions/classes
- Spaces around operators and after commas
- No trailing whitespace