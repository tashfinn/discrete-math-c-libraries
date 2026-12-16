# Discrete Math C Libraries

Two small C libraries written for **CSE106 – Discrete Mathematics** (East West University, Fall 2026).

**Author:** Miftahul Islam Tashfin (2022-3-60-034)

| File | Contents |
|------|----------|
| `numberTheory.h` / `numberTheory.c` | `GCD`, `isPrime`, `nPr`, `nCr` |
| `graphTheory.h` / `graphTheory.c` | `createGraph`, `createAdjacencyMatrix`, `printDegree` |
| `main.c` | Test program that calls every function |

## Documents

- [Project report](docs/2022-3-60-034_CSE106_Report.pdf)
- [User manual](docs/2022-3-60-034_CSE106_UserManual.pdf)

## Build and run

```
gcc -Wall -o program main.c numberTheory.c graphTheory.c
./program            # all tests (Windows: program.exe)
./program gcd        # one group: gcd, prime, npr, ncr, edgelist, undirected, directed, invalid
```

## Notes

- Arrays returned by `createGraph` and `createAdjacencyMatrix` are one memory block each: free them with a single `free(ptr)`.
- The graph library seeds the random number generator itself, once per run. Do not call `srand()`.
- Uses only the C standard library.
