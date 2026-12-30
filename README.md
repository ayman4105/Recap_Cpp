# Modern C++ Recap — Telemetry Logging System

A hands-on C++ review and technical interview preparation, rebuilding the Telemetry Logging System step by step using C++17 on Linux.

## Study workflow

1. Understand the concept and example.
2. Predict the output before running the code.
3. Write the code yourself, then build and debug it.
4. Review the interview questions at the end of each topic.
5. Solve one problem-solving exercise daily.

## Fundamentals

| # | Topic | Status |
|---|---|---|
| 01 | [Data Types & I/O](docs/01-fundamentals/01-data-types.md) | Reviewed |
| 02 | [Operators, Casting & Integer Promotion](docs/01-fundamentals/02-operators-conversions.md) | Reviewed |
| 03 | [Conditions & Loops](docs/01-fundamentals/03-conditions-loops.md) | Reviewed |
| 04 | [Functions & Overloading](docs/01-fundamentals/04-functions.md) | Reviewed |
| 05 | [Arrays & Strings](docs/01-fundamentals/05-arrays-strings.md) | Reviewed |
| 06 | [Pointers & References](docs/01-fundamentals/06-pointers-references.md) | Reviewed |
| 07 | [Memory Layout & Lifetime](docs/01-fundamentals/07-memory.md) | Reviewed |
| 08 | [const, constexpr, static, volatile](docs/01-fundamentals/08-keywords.md) | Reviewed |
| 09 | [Struct & Enum](docs/01-fundamentals/09-struct-enum.md) | Reviewed |

## OOP

| # | Topic | Status |
|---|---|---|
| 10 | [Classes, Objects, this & Shadowing](docs/02-oop/10-classes-this.md) | Reviewed |
| 11 | [Constructors & Destructors](docs/02-oop/11-constructors-destructors.md) | Reviewed |
| 12 | [Initializer List](docs/02-oop/12-initializer-list.md) | Reviewed |
| 13 | [Encapsulation & Abstraction](docs/02-oop/13-encapsulation-abstraction.md) | Reviewed |
| 14 | [Inheritance & Composition](docs/02-oop/14-inheritance-composition.md) | Reviewed |
| 15 | [Polymorphism, Vtable & Vptr](docs/02-oop/15-polymorphism.md) | Reviewed |
| 16 | [Pure Virtual, Abstract Class & Virtual Destructor](docs/02-oop/16-abstract-virtual-destructor.md) | Reviewed — revisit |
| Bonus | [Operator Overloading, friend & ostream](docs/02-oop/17-operator-overloading.md) | Implemented |

## Applied C++ topics — Day 1

- [File Handling & RAII introduction](docs/03-project/05-file-handling.md)
- [Vector, range-based for & auto](docs/03-project/06-vector-range-for.md)
- [Strategy Pattern & Open/Closed Principle](docs/03-project/07-strategy-pattern.md)
- [Error Handling & testing checklist](docs/03-project/08-error-handling-testing.md)

## Project

- [Architecture, six phases & progress](docs/03-project/01-overview.md)
- [Phase 01 — core implementation & interview summary](docs/03-project/02-phase-01.md)
- [Build, linking errors & troubleshooting](docs/03-project/03-build-debug.md)
- [Interview recap & next steps](docs/03-project/04-interview-progress.md)

## Current checkpoint — 30 December 2026

| Item | Status |
|---|---|
| Fundamentals & OOP | Reviewed (16 topics) |
| LogMessage + operator<< bonus | Implemented |
| ILogSink | Implemented |
| ConsoleSinkImpl | Tested |
| FileSinkImpl | Tested: append mode |
| LogManager | Implemented |
| CMake + GLOB_RECURSE | Build verified |
| Integration | Passed: three messages, both sinks, repeated executions |
| Error handling | Null guard written; file error checks reviewed, not yet verified on failure paths |
| Strategy Pattern | Reviewed |
| Independent buffer tests / unit tests | Pending |
| CMake module libraries / Bazel / PlantUML diagrams | Not implemented |
| Daily problem solving | Pending |
| Phase 02 onward | Not started |

**Phase 01 core functionality is implemented and integration-tested.** Additional grading requirements and failure-path tests are not all complete.

### Build and run

From the repository root:

```bash
cd project
cmake -S . -B build
cmake --build build
./build/telemetry
cat text.txt
```

Run the program again to verify that FileSink appends messages without deleting previous entries. The text.txt file is created relative to the working directory.

These notes document the review and code shared during the conversation; they are not a direct inspection of the latest source code on the workstation. The error-handling examples describe the proposed version that still needs testing.
