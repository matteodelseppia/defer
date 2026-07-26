# defer

`defer` is a tiny C++11 header-only library that lets you defer the execution
of a callable to the end of the current scope, similar to Go's `defer`.

```cpp
#include <iostream>
#include "defer/defer.hpp"

int main() {
  auto deferred_print = dts::make_defer([]() {
    std::cout << "Deferred print" << std::endl;
  });

  std::cout << "This must be printed first" << std::endl;
}
```

## Requirements

- A C++11 (or newer) compiler
- CMake 3.14+ (only needed to use the CMake integration below)

## Usage with CMake FetchContent

```cmake
include(FetchContent)

FetchContent_Declare(
  defer
  GIT_REPOSITORY https://github.com/matteodelseppia/defer.git
  GIT_TAG        main # pin to a tag/commit in production
)
FetchContent_MakeAvailable(defer)

target_link_libraries(your_target PRIVATE defer::defer)
```

## Usage with find_package

```bash
cmake -S . -B build
cmake --build build
cmake --install build --prefix /usr/local
```

```cmake
find_package(defer REQUIRED)
target_link_libraries(your_target PRIVATE defer::defer)
```

## Manual usage

Since `defer` is header-only, you can also just copy `include/defer/defer.hpp`
into your project and add it to your include path.

## Building the example

```bash
cmake -S . -B build
cmake --build build
./build/examples/defer_example
```

## Running the tests

The test suite uses [Catch2](https://github.com/catchorg/Catch2) (fetched
automatically via `FetchContent`) and runs on every pull request and on
every push to `main` via GitHub Actions.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
