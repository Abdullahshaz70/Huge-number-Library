# Huge Number Library

An arbitrary-precision number library written from scratch in C++ — no external big-integer dependencies.

It provides two types that behave like built-in numbers but have no size limit:

- **`HugeNum`** — arbitrary-precision signed integers.
- **`HugeNumFloat`** — arbitrary-precision floating-point values.

## Features

- Full operator overloading: `+`, `-`, `*`, `/`, `%`, unary `-`
- Comparisons: `==`, `!=`, `<`, `>`, `<=`, `>=`
- Compound assignment: `+=`, `-=`, `*=`, `/=`, `%=`
- Pre/post increment and decrement (`++`, `--`)
- Stream I/O via overloaded `>>` and `<<`
- Helpers such as `Abs()` and digit access
- Internally stores digits in a `std::vector<int>` and implements long multiplication and division by hand

## Usage

```cpp
#include "HugeNum.h"

int main() {
    HugeNum a, b;
    std::cin >> a >> b;        // read two huge integers
    std::cout << a * b << "\n"; // multiply with no overflow
}
```

## Build

Open `Huge number Library.sln` in Visual Studio, or compile the sources directly:

```bash
g++ -std=c++17 HugeNum.cpp HugeNumFloat.cpp bsai24082.cpp -o hugenum
```
