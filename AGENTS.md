# AGENTS.md

## Cursor Cloud specific instructions

### Tech Stack
- **Language**: C/C++17
- **Build system**: CMake (>= 3.14)
- **Compiler**: GCC 13 (use `-DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++` — the default clang on this environment cannot link libstdc++)

### Build & Run

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
cmake --build build
./build/src/fw_upgrade_service
```

### Tests

```bash
ctest --test-dir build --output-on-failure
```

### Flowchart

The FW Whitelist Addition Request flowchart is in `docs/`:
- Source: `docs/fw_whitelist_addition_flowchart.dot` (Graphviz DOT)
- Rendered: `docs/fw_whitelist_addition_flowchart.png`, `.svg`
- Markdown with Mermaid: `docs/fw_whitelist_addition_flowchart.md`

Re-render after editing the `.dot` file:
```bash
dot -Tpng -Gdpi=150 docs/fw_whitelist_addition_flowchart.dot -o docs/fw_whitelist_addition_flowchart.png
```

### Gotchas
- The default compiler (`/usr/bin/c++` → clang 18) cannot find `-lstdc++`. Always specify GCC explicitly with CMake.
- `graphviz` system package is required for rendering `.dot` files.
