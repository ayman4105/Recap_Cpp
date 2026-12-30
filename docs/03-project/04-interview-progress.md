# Interview Recap & Progress

## Scores observed in practice (selected)
| Topic | Score | Next review |
|---|---|---|
| this / shadowing, final confirmation | 10/10 | Retained |
| Constructors/destructors | 7.5/10 | Reverse order and outer scope |
| Initializer list | 9/10 | Reference initialization vs assignment |
| Encapsulation / abstraction | 8/10 | protected access |
| Inheritance final confirmation | 10/10 | Revisit multilevel access |
| Polymorphism | 8.5/10 | vtable entries vs vptr |
| Pure virtual initial | 5.5/10 | Instantiation, inherited implementation |
| Abstract class reassessment | 4/10 | Public upcasting; concrete grandchild |
| Final abstract class check | 6/10 | Output correct, incomplete verbal answer |
| Operator overloading implementation | 9/10 | Const correctness and formatting |
| ILogSink | 10/10 | Ready |
| ConsoleSinkImpl | 9/10 | Linked and tested |

| FileSink header / implementation / test | 9.5 / 8 / 10 | Opening failures and stream state |
| Vector + polymorphism exercise | 10/10 | Correct pointer storage |
| auto copy vs reference (retest) | 10/10 | Local lifetime, pointer copies |
| LogManager header and core implementation | 10/10 | Non-owning lifetime |
| Integration test | 10/10 | Console and file output confirmed |
| Null pointer guard | 9/10 | Diagnostic message |
| File error handling | 7/10 | Check write state |
| Failed constructor open — reassessment | 10/10 | Object still exists |
| Strategy Pattern | 7/10 | Distinguish Strategy from OCP, pointer vs reference |
| Phase 01 architecture explanation | 8/10 | One message, many sinks; no pop in Phase 01 |

Scores are per exercise, not a verified assessment of interview readiness.

## Quick interview questions

- Explain integer promotion and why uint8_t(250) + uint8_t(10) is 260 but stored uint8_t is 4.
- Explain why int32_t(-1) < uint32_t(1) is false on the usual 32-bit int platform.
- What does this point to? Why can't static member functions access this?
- Why initialize const/reference members in the initializer list?
- What changes between public/protected/private inheritance?
- What if a derived class leaves one pure virtual function unimplemented?
- Why should polymorphic deletion use a virtual destructor?
- Why does operator<< take and return std::ostream&?
- Why did g++ main.cpp produce undefined reference and adding cpp expose multiple definition?

## Phase 01 final answer

See [Final Interview Summary](02-phase-01.md#final-interview-summary) in the project documentation.

Points that needed correction in the answer:
- Two sinks, not two messages.
- write() is declared pure virtual in ILogSink and implemented in the concrete classes.
- We pass a sink address (pointer), not a reference.
- The manager stores a copy in the buffer and routes the current message; it does not pop the message.
- Strategy means interchangeable implementations through an interface; OCP means extension without modifying the manager.

## Next session

1. Test nullptr and invalid file opening; check the error messages.
2. Complete the daily problem-solving exercise (not yet recorded as solved).
3. Start Phase 02: RAII, Copy & Move Semantics, Rule of 3/5/0, Smart Pointers and Data Sources.
4. Module-library CMake, formal unit tests, Bazel and PlantUML are separately tracked grading items, not claimed complete.
