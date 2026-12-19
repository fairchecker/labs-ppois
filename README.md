# PPOIS Labs

Laboratory assignments for the **PPOIS** course at BSUIR.

## Projects

- **Englorus** — Laboratory assignment 1.
- **Polynomial** — Laboratory assignment 1.
- **Museum** — Laboratory assignment 2.
- **Logistics** — Laboratory assignment 3.
- **[Generics](lab4/README.md)** — Laboratory assignment 4, variant 7. Shell sort, LSD radix sort and an undirected graph.

## Build

The projects use CMake and a C++ compiler.

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

Run these commands from the directory containing the relevant `CMakeLists.txt`.

## Releases

Precompiled Linux binaries are available in the [GitHub Releases](https://github.com/fairchecker/labs-ppois/releases) section.

## License

This repository is intended for educational purposes.
