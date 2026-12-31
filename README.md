# FlatArray

A lightweight C++ multidimensional array container backed by contiguous memory.

## Overview

FlatArray is a lightweight multidimensional array container implemented using a single contiguous memory block (`std::vector`).

Instead of using nested vectors such as `std::vector<std::vector<std::vector<T>>>`, FlatArray stores all elements in a single one-dimensional array and provides multidimensional indexing.

## Features

- **Contiguous Memory** — All elements are stored in a single contiguous memory block.
- **Compile-time Dimension Constraint** — The number of dimensions is specified at compile time.
- **Multidimensional Indexing** — Access elements using natural multidimensional indices.
- **Bounds Checking** — Check indices before accessing elements.
- **Type Constraints** — Restrict dimension and index arguments to integral types.
- **Automatic Initialization** — Elements are value-initialized during construction.

## Requirements

- C++20 or later
- Standard C++ library with C++20 ranges support

## Usage

```cpp
#include "FlatArray.hpp"
#include <iostream>

int main() {
    // Create a 3-dimensional array: 3 × 2 × 2
    Flat<int, 3> arr(3, 2, 2);

    // Assign values
    arr.at(0, 0, 0) = 1;
    arr.at(1, 1, 1) = 2;
    arr.at(2, 0, 0) = 3;
    arr.at(2, 1, 1) = 4;

    // Access elements
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                std::cout << arr.at(i, j, k) << ' ';
            }
            std::cout << '\n';
        }
        std::cout << '\n';
    }

    return 0;
}
```

## How It Works

FlatArray converts multidimensional indices into a one-dimensional offset.

For a three-dimensional array with dimensions:

\[
D_0 \times D_1 \times D_2
\]

The linear index is calculated as:

\[
index(i,j,k)=i(D_1D_2)+jD_2+k
\]

For example, consider an array with dimensions `3 × 2 × 2`:

| Dimension | Size | Stride |
|---|---:|---:|
| 0 | 3 | 4 |
| 1 | 2 | 2 |
| 2 | 2 | 1 |

Accessing `arr.at(2, 1, 1)` maps to:

\[
2 \times 4 + 1 \times 2 + 1 = 11
\]

All elements are stored in a single `std::vector<T>`.

## Memory Layout

FlatArray uses row-major memory layout.

For a `3 × 2 × 2` array, the underlying storage is equivalent to:

```text
[0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11]
```

The last dimension changes fastest.

## Project Status

This project is currently under development.

Future improvements may include:

- Const-correct element access
- `operator()` indexing
- Compile-time storage of dimension metadata
- Overflow-safe size calculation
- Custom memory layouts
- Integration with `std::mdspan`
- Dynamic-dimensional arrays

## License

MIT License