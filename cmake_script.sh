#!/bin/sh
cmake \
  -DCMAKE_PREFIX_PATH="/usr/lib/llvm-18/lib/cmake" \
  -D CMAKE_C_COMPILER=/usr/bin/clang \
  -D CMAKE_CXX_COMPILER=/usr/bin/clang++ \
  -DLLVM_DIR=/usr/lib/llvm-18/lib/cmake/llvm \
  -DCLANG_DIR=/usr/lib/llvm-18/lib/cmake/clang \
  -B build src
