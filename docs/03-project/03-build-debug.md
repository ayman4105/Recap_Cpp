# Build, Linking & Debugging

## Manual build (current structure)
From Recap_Cpp/project:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -Iinclude/sinks \
    main.cpp src/LogMessage.cpp src/LogManager.cpp \
    src/sinks/ConsoleSinkImpl.cpp src/sinks/FileSinkImpl.cpp \
    -o telemetry
./telemetry
```

-I adds a header search path; it does not automatically compile the .cpp files in that directory.

```text
Preprocessing -> Compilation -> Assembly -> Linking
 .cpp + headers    source code   object.o    executable
```

## Error 1 — undefined reference
Observed after g++ main.cpp -o telemetry:

```text
undefined reference to ConsoleSinkImpl::write(LogMessage const&)
undefined reference to vtable for ConsoleSinkImpl
```
The declaration was available, but the definition did not participate in linking because ConsoleSinkImpl.cpp was missing from the build command. In this case, the vtable error resulted from the missing virtual function definition.

## Error 2 — file not found
```text
fatal error: src/LogMessage.cpp: No such file or directory
```
The file did not exist yet; check paths using find or ls.

## Error 3 — multiple definition
```text
multiple definition of operator<<(std::ostream&, LogMessage const&)
```
The non-inline operator definition was in a header included by main.cpp and ConsoleSinkImpl.cpp. Each translation unit contained a definition. The solution is to place the declaration in .hpp and a single definition in .cpp. An inline definition is a valid alternative if it satisfies ODR requirements.

#pragma once prevents repeated inclusion within the same translation unit, but not multiple definitions across translation units.

## Error 4 — VS Code diagnostic
Clang-tidy reported redefinition of operator<< after a successful g++ build and correct output. It was probably a stale diagnostic, but this was not confirmed. Save all files, use Developer: Reload Window, and if the warning persists, inspect the header/definition and editor build configuration.

## CMake — current build

CMake is a build system generator, not a compiler. It reads CMakeLists.txt and generates Makefiles or Ninja build files depending on the selected generator. The compiler and linker carry out the build.

```cmake
cmake_minimum_required(VERSION 3.16)
project(TelemetryLoggingSystem LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
add_executable(telemetry main.cpp ${SOURCES})
target_include_directories(telemetry PRIVATE include include/sinks)
target_compile_options(telemetry PRIVATE -Wall -Wextra)
```

GLOB searches a directory, while GLOB_RECURSE includes subdirectories. CONFIGURE_DEPENDS makes the build system recheck matching files; generator support may vary. Explicit source lists offer more control in large projects; globbing was chosen here for ease of practice.

```bash
cmake -S . -B build
cmake --build build
./build/telemetry
cat text.txt
```

Observed status: `[100%] Built target telemetry`. Configuration, generation and build succeeded, including linkage of LogManager and FileSink. The current version has a single executable target; module libraries have not yet been implemented.

## Git hygiene

Place these rules in .gitignore in the repository root:

```gitignore
build/
/project/telemetry
*.o
.vscode/
/project/text.txt
```

Ignoring text.txt is a documentation recommendation for the runtime log if it is not intended for version control. build/ ignores directories with that name at every level, whereas /build/ only ignores the root build directory.

If the executable was already tracked before adding .gitignore:

```bash
git rm --cached --ignore-unmatch project/telemetry
git check-ignore -v project/build/ project/telemetry
git status
```

--cached removes the file from the Git index, not the workstation. Do not use git rm without --cached if the local executable must be retained.

## Interview
CMake helps manage sources, flags and dependencies, but does not automatically prevent C++ errors, ODR violations or missing definitions.
