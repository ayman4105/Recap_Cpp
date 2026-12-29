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

## Next session

1. Prepare minimal CMake build configuration and verify it, or finish FileSink first if preferred.
2. Implement FileSinkImpl.
3. Implement LogManager + strategy via interface.
4. Verify console and file outputs, routing to multiple sinks.
5. Do daily problem-solving task (not yet recorded as completed).
6. Begin Phase 02 only after Phase 01 is verified.
