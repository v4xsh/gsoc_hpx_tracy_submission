# HPX Parallel Matrix Multiplication

This repository contains a simple parallel matrix multiplication implemented with HPX.

## Files

- `matrix_multiplication_hpx.cpp`
- `CMakeLists.txt`

## Build

```bash
cmake -S . -B build -DHPX_DIR=/path/to/hpx/install/lib/cmake/HPX
cmake --build build -j8
```

## Run

```bash
./build/matrix_multiplication_hpx --n=4 --m=5 --k=3 --seed=42
```
