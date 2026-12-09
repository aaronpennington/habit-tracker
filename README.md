# habit-tracker
Command line habit tracking application

## Build Prerequisites
- CMake 3.15+

- gcc 14.2+

- clang-format 18.1 (required for 'format' build target)

## Build
```code
mkdir build
cd build
cmake .. --preset gcc-dev
cmake --build .
```

The executable will be built as `habit-tracker`.
