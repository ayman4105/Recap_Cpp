# C++ Resource Management — Day 2

This folder continues the C++ fundamentals and OOP revision from topics 01–17. It contains the completed resource management topics and prepares for Telemetry Phase 2. All examples target C++17.

## Study Order

| Topic | Document |
|---|---|
| 18 | [Lvalues and Rvalues](18-lvalues-rvalues.md) |
| 19 | [Pointer and Memory Ownership](19-pointer-memory-ownership.md) |
| 20 | [Copy Constructor](20-copy-constructor.md) |
| 21 | [Copy Assignment Operator](21-copy-assignment.md) |
| 22 | [Shallow Copy and Deep Copy](22-shallow-deep-copy.md) |
| 23 | [Move Semantics](23-move-semantics.md) |
| 24 | [Resource Acquisition Is Initialization (RAII)](24-raii.md) |
| 25 | [Rule of Three, Five and Zero](25-rule-of-three-five-zero.md) |
| 26 | [Practical Exercise — Sensor Class](26-practical-sensor.md) |
| 27 | [Resource Management in the Telemetry Project](27-telemetry-resource-management.md) |
| 28 | [Unique Pointer — Exclusive Ownership](28-unique-ptr.md) |
| 29 | [Shared Pointer — Shared Ownership](29-shared-ptr.md) |
| 30 | [Weak Pointer — Non-owning Observation](30-weak-ptr.md) |
| 31 | [Circular Ownership](31-circular-reference.md) |
| 32 | [Smart Pointers — Revision Summary](32-smart-pointers-summary.md) |

## Progress and Evaluation

- [x] Lvalue and rvalue references
- [x] Pointer address versus pointed-to value
- [x] Constructor and destructor practice
- [x] Deep copy constructor
- [x] Deep copy assignment
- [x] Move constructor
- [x] Move assignment
- [x] RAII
- [x] Rule of Three, Five and Zero
- [x] Smart pointers: unique_ptr, shared_ptr and weak_ptr (concepts and practical exercises covered)
- [x] Circular ownership: concept and interview tracing reviewed
- [ ] Circular ownership: independent implementation (deferred)
- [ ] Smart pointer follow-up revision: move ownership, control blocks and weak_ptr lock lifetime
- [ ] Telemetry Phase 2 implementation

### Practice results

| Exercise | Score |
|---|---:|
| Constructor and destructor | 9/10 |
| Deep copy constructor | 10/10 |
| Deep copy assignment | 10/10 |
| Move constructor | 9/10 |
| Move assignment | 10/10 |
| Final copy/move interview | 10/10 |
| RAII interview | 9.5/10 |
| Rule of Three/Five/Zero interview | 10/10 |
| unique_ptr practical exercise | 9/10 |
| unique_ptr interview | 9/10 |
| shared_ptr practical exercise | 10/10 |
| shared_ptr initial interview | 6.5/10 |
| shared_ptr ownership follow-up | 9/10 |
| weak_ptr practical exercise | 9/10 |
| weak_ptr interview | 6/10 |
| Circular ownership initial interview | 4/10 |
| Circular ownership follow-up | 5/10 |

The practical copy/move exercises scored 48/50. Continue revisiting pointer ownership and moved-from states. The additional circular ownership exercise was deferred; it is not counted as completed. Telemetry Phase 2 is the next implementation stage.

## Related Documentation

- [Pointer and reference fundamentals](../01-fundamentals/06-pointers-references.md)
- [Constructors and destructors](../02-oop/11-constructors-destructors.md)
- [Telemetry Phase 1](../03-project/02-phase-01.md)
