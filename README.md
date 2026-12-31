# FlatArray

A lightweight C++ multidimensional array container backed by contiguous memory.

## Overview

FlatArray is a lightweight, header-only C++ multidimensional array container.

Unlike nested containers such as `std::vector<std::vector<std::vector<T>>>`, FlatArray stores all elements in a single contiguous memory block using `std::vector<T>`.

It provides multidimensional indexing while maintaining the efficiency and simplicity of one-dimensional storage.

## Features

- **Contiguous Memory** — All elements are stored in a single contiguous memory block.
- **Compile-time Dimensionality** — The number of dimensions is specified at compile time.
- **Multidimensional Indexing** — Access elements using natural multidimensional indices.
- **Bounds-checked Access** — Use `at()` to check indices before accessing elements.
- **Unchecked Access** — Use `operator()` for direct element access without bounds checking.
- **Type Constraints** — Dimension and index arguments are restricted to integral types.
- **Fixed-size Metadata** — Dimension sizes and strides are stored using `std::array`.
- **Raw Data Access** — Access the underlying contiguous memory through `data()`.
- **Automatic Initialization** — Elements are value-initialized during construction.

## Requirements

- C++20 or later
- A C++20-compatible compiler

## Installation

FlatArray is a header-only library.

Simply include the header file in your project:

```cpp
#include "FlatArray.hpp"
```

No additional dependencies are required beyond the C++ standard library.

## Usage

### Basic Example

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

### Element Access

FlatArray provides two element access methods:

**1. Checked access with `at()`**

```cpp
arr.at(1, 1, 1) = 100;
```

Checks whether all indices are within their corresponding dimensions. Throws `std::out_of_range` if an index is invalid.

**2. Unchecked access with `operator()`**

```cpp
arr(1, 1, 1) = 100;
```

Directly accesses the underlying memory without bounds checking.

The caller is responsible for providing valid indices.

### Container Information

```cpp
// Total number of elements
size_t n = arr.size();

// Get the size of a specific dimension (zero-based)
size_t d = arr.extent(0);

// Access underlying contiguous memory
int* ptr = arr.data();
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

| Dimension | Extent | Stride |
|---|---:|---:|
| 0 | 3 | 4 |
| 1 | 2 | 2 |
| 2 | 2 | 1 |

Accessing `arr(2, 1, 1)` maps to:

\[
2 \times 4 + 1 \times 2 + 1 = 11
\]

All elements are stored in a single `std::vector<T>`.

## Memory Layout

FlatArray uses row-major memory layout.

The last dimension changes fastest.

For a `3 × 2 × 2` array, the underlying storage is equivalent to:

```text
[0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11]
```

## Project Status

FlatArray is currently under development.

Planned improvements:

- Const-qualified multidimensional access
- Integration with `std::mdspan`
- Custom memory layouts
- Dynamic-dimensional arrays
- Slicing and subarray views
- Performance benchmarks

## License

MIT License