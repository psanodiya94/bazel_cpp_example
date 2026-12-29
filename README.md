# Bazel C++ Example Project

This is a sample C++ project demonstrating how to use Bazel build system for C++ development.

## Creating a New Bazel C++ Project

### Step 1: Initialize the Project

1. **Create project directory**:

   ```bash
   mkdir my_cpp_project
   cd my_cpp_project
   ```

2. **Create MODULE.bazel file** (defines the workspace):

   ```python
   module(
       name = "my_cpp_project",
       version = "1.0",
   )
   ```

3. **Create .bazelrc file** (build configuration):

   ```bash
   # Use C++17 standard
   build --cxxopt=-std=c++17
   build --host_cxxopt=-std=c++17
   
   # Show compilation errors and warnings
   build --copt=-Wall
   build --copt=-Wextra
   
   # Enable optimizations for release builds
   build:opt --copt=-O2
   build:opt --copt=-DNDEBUG
   
   # Debug build configuration
   build:dbg --copt=-g
   build:dbg --copt=-O0
   ```

### Step 2: Create Your First Executable

1. **Create main.cpp**:

   ```cpp
   #include <iostream>
   
   int main() {
       std::cout << "Hello, Bazel!" << std::endl;
       return 0;
   }
   ```

2. **Create BUILD file** in the root directory:

   ```python
   cc_binary(
       name = "main",
       srcs = ["main.cpp"],
       copts = ["-std=c++17"],
   )
   ```

3. **Build and run**:

   ```bash
   bazel build //:main
   bazel run //:main
   ```

### Step 3: Create a Library

1. **Create library directory**:

   ```bash
   mkdir lib
   ```

2. **Create header file** (`lib/mylib.h`):

   ```cpp
   #pragma once
   
   class MyLib {
   public:
       static void sayHello();
   };
   ```

3. **Create implementation file** (`lib/mylib.cpp`):

   ```cpp
   #include "mylib.h"
   #include <iostream>
   
   void MyLib::sayHello() {
       std::cout << "Hello from MyLib!" << std::endl;
   }
   ```

4. **Create BUILD file** (`lib/BUILD`):

   ```python
   cc_library(
       name = "mylib",
       srcs = ["mylib.cpp"],
       hdrs = ["mylib.h"],
       copts = ["-std=c++17"],
       visibility = ["//visibility:public"],
   )
   ```

5. **Update main.cpp to use the library**:

   ```cpp
   #include <iostream>
   #include "lib/mylib.h"
   
   int main() {
       std::cout << "Hello, Bazel!" << std::endl;
       MyLib::sayHello();
       return 0;
   }
   ```

6. **Update root BUILD file** to depend on the library:

   ```python
   cc_binary(
       name = "main",
       srcs = ["main.cpp"],
       deps = ["//lib:mylib"],
       copts = ["-std=c++17"],
   )
   ```

### Step 4: Add Unit Tests

1. **Create test directory**:

   ```bash
   mkdir test
   ```

2. **Create test file** (`test/mylib_test.cpp`):

   ```cpp
   #include "../lib/mylib.h"
   #include <cassert>
   #include <iostream>
   
   void test_sayHello() {
       // Test that sayHello doesn't crash
       MyLib::sayHello();
       std::cout << "✓ sayHello test passed" << std::endl;
   }
   
   int main() {
       std::cout << "Running MyLib tests..." << std::endl;
       test_sayHello();
       std::cout << "All tests passed! ✅" << std::endl;
       return 0;
   }
   ```

3. **Create test BUILD file** (`test/BUILD`):

   ```python
   cc_test(
       name = "mylib_test",
       srcs = ["mylib_test.cpp"],
       deps = ["//lib:mylib"],
       copts = ["-std=c++17"],
   )
   ```

4. **Run tests**:

   ```bash
   bazel test //test:mylib_test
   bazel test //test:mylib_test --test_output=all  # Verbose output
   ```

### Step 5: Essential Bazel Concepts

#### Target Types

- **`cc_binary`**: Creates an executable
- **`cc_library`**: Creates a static library
- **`cc_test`**: Creates a test executable

#### Common Attributes

- **`name`**: Target name (required)
- **`srcs`**: Source files (.cpp, .cc)
- **`hdrs`**: Header files (.h, .hpp)
- **`deps`**: Dependencies on other targets
- **`copts`**: Compiler options
- **`visibility`**: Who can depend on this target

#### Dependency Syntax

- **`//lib:mylib`**: Target `mylib` in `lib` package
- **`//:main`**: Target `main` in root package
- **`//...`**: All targets in all packages (for queries)

### Step 6: Advanced Features

#### Using External Dependencies

```python
# In MODULE.bazel
bazel_dep(name = "googletest", version = "1.14.0")
```

#### Conditional Compilation

```python
cc_library(
    name = "platform_lib",
    srcs = select({
        "@platforms//os:linux": ["linux_impl.cpp"],
        "@platforms//os:windows": ["windows_impl.cpp"],
        "//conditions:default": ["default_impl.cpp"],
    }),
)
```

#### Custom Build Configurations

```bash
# In .bazelrc
build:release --copt=-O3 --copt=-DNDEBUG
build:debug --copt=-g --copt=-O0

# Usage:
bazel build --config=release //:main
```

## Project Structure

```bash
bazel_cpp_example/
├── MODULE.bazel          # Bazel module definition
├── .bazelrc             # Bazel configuration
├── BUILD                # Main build file
├── main.cpp             # Main application
├── lib/
│   ├── BUILD            # Library build file
│   ├── calculator.h     # Calculator header
│   └── calculator.cpp   # Calculator implementation
└── test/
    ├── BUILD            # Test build file
    └── calculator_test.cpp  # Unit tests
```

## Building and Running

### Build the main application

```bash
bazel build //:main
```

### Run the main application

```bash
bazel run //:main
```

### Build and run tests

```bash
bazel test //test:calculator_test
```

### Run tests with verbose output

```bash
bazel test //test:calculator_test --test_output=all
```

## Build Configurations

The project includes several build configurations in `.bazelrc`:

- **Default**: C++17 standard with warnings enabled
- **Optimized**: `bazel build --config=opt //:main`
- **Debug**: `bazel build --config=dbg //:main`

## Features Demonstrated

1. **Library Creation**: The `calculator` library shows how to create reusable C++ libraries
2. **Binary Targets**: The main application demonstrates creating executable targets
3. **Testing**: Unit tests show how to test your C++ code with Bazel
4. **Dependencies**: Proper dependency management between targets
5. **C++17 Features**: Modern C++ standards and features

## Bazel Commands Reference

### Basic Commands

- `bazel build <target>` - Build a specific target
- `bazel run <target>` - Build and run a target
- `bazel test <target>` - Build and run tests
- `bazel clean` - Clean build artifacts
- `bazel query <query>` - Query build graph
- `bazel info` - Show build information

### Useful Query Commands

- `bazel query '//...'` - List all targets in workspace
- `bazel query 'deps(//:main)'` - Show dependencies of main target
- `bazel query 'rdeps(//..., //lib:calculator)'` - Show what depends on calculator
- `bazel query 'kind(cc_library, //...)'` - List all C++ libraries

### Build with Options

- `bazel build --config=opt //:main` - Optimized build
- `bazel build --config=dbg //:main` - Debug build
- `bazel build -s //:main` - Show subcommands (verbose)
- `bazel build --verbose_failures //:main` - Show detailed error messages

## Troubleshooting

### Common Issues and Solutions

#### 1. "No such file or directory" errors

```bash
# Check if files exist and paths are correct
find . -name "*.cpp" -o -name "*.h"

# Verify BUILD file syntax
bazel query --output=label //:main
```

#### 2. Compilation errors

```bash
# Build with verbose output to see full command
bazel build -s //:main

# Show compiler warnings
bazel build --config=dbg //:main
```

#### 3. Dependency issues

```bash
# Check dependency graph
bazel query --output=graph deps(//:main) | dot -Tpng > deps.png

# Verify visibility settings
bazel query 'visible(//lib:calculator, //:main)'
```

#### 4. Clean build environment

```bash
# Clean everything
bazel clean --expunge

# Remove external repositories
bazel clean --expunge_async
```

## Best Practices

### 1. Project Organization

- **One package per directory**: Each directory with a BUILD file is a package
- **Group related code**: Put related classes/functions in the same library
- **Separate concerns**: Keep libraries, binaries, and tests in different packages when appropriate

### 2. BUILD File Guidelines

- **Explicit dependencies**: Always declare dependencies explicitly
- **Minimal visibility**: Use specific visibility instead of "//visibility:public" when possible
- **Consistent naming**: Use consistent naming conventions for targets

### 3. Header Management

- **Include guards**: Use `#pragma once` or include guards
- **Forward declarations**: Use forward declarations to reduce compilation time
- **Minimal includes**: Only include what you use

### 4. Testing Strategy

- **Unit tests**: Test individual functions/classes
- **Integration tests**: Test component interactions
- **Test naming**: Use descriptive test names

### 5. Performance Tips

- **Incremental builds**: Bazel automatically handles incremental compilation
- **Remote caching**: Use `--remote_cache` for team builds
- **Parallel builds**: Bazel builds in parallel by default

## External Dependencies

### Adding External Libraries

1. **Add to MODULE.bazel**:

   ```python
   bazel_dep(name = "googletest", version = "1.14.0")
   bazel_dep(name = "abseil-cpp", version = "20230125.3")
   ```

2. **Use in BUILD files**:

   ```python
   cc_test(
       name = "my_test",
       srcs = ["my_test.cpp"],
       deps = [
           "@googletest//:gtest_main",
           "@abseil-cpp//absl/strings",
       ],
   )
   ```

### Common C++ Dependencies

- **GoogleTest**: `bazel_dep(name = "googletest", version = "1.14.0")`
- **Abseil**: `bazel_dep(name = "abseil-cpp", version = "20230125.3")`
- **Protobuf**: `bazel_dep(name = "protobuf", version = "21.7")`
- **gRPC**: `bazel_dep(name = "grpc", version = "1.48.0")`

## IDE Integration

### VS Code

1. Install the Bazel extension
2. Configure in `.vscode/settings.json`:

   ```json
   {
     "bazel.buildifierExecutable": "/usr/local/bin/buildifier",
     "bazel.enableCodeLens": true
   }
   ```

### CLion

1. Install the Bazel plugin
2. Import project and select MODULE.bazel
3. Configure C++ standard in project settings

## Debugging

### Debug with GDB

```bash
# Build with debug symbols
bazel build --config=dbg //:main

# Run with GDB
gdb bazel-bin/main
```

### Memory Debugging

```bash
# Build with AddressSanitizer
bazel build --config=asan //:main

# Run to detect memory issues
bazel run --config=asan //:main
```

## Author

Created and maintained by [Pradumn Sanodiya](https://github.com/psanodiya94).
