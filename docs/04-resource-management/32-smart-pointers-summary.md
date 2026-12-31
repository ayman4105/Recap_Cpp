# Smart Pointers — Revision Summary

## Study order

1. [Exclusive ownership](28-unique-ptr.md)
2. [Shared ownership](29-shared-ptr.md)
3. [Weak observation](30-weak-ptr.md)
4. [Circular ownership](31-circular-reference.md)

## Quick comparison

| Feature | unique_ptr | shared_ptr | weak_ptr |
|---|---|---|---|
| Ownership | Exclusive | Shared | None |
| Copyable | No | Yes | Yes |
| Movable | Yes | Yes | Yes |
| Direct dereference | If non-null | If non-null | No |
| Strong reference count | No | Yes | Observes it |
| get() | Yes | Yes | No |
| reset() | Yes | Yes | Yes |
| release() | Yes | No | No |
| expired()/lock() | No | No | Yes |

Prefer a value member where practical, unique_ptr for exclusive dynamic ownership, and shared_ptr only when shared lifetime is genuinely required.

## Telemetry connection

The Phase 1 LogManager stores non-owning sink pointers, so it must not delete those sinks. Their lifetime must cover all uses by the manager. Using smart pointers should follow an explicit ownership decision rather than replacing every raw pointer mechanically.

For Phase 2, a move-only RAII wrapper can manage a native POSIX file or socket descriptor. It must release the descriptor exactly once, and should not allow accidental copying of exclusive ownership.

## Progress

| Topic | Status |
|---|---|
| unique_ptr | Practical exercise completed |
| shared_ptr | Practical exercise completed; revisit move and control block tracing |
| weak_ptr | Practical exercise reviewed; revisit lock lifetime |
| Circular reference | Concept reviewed; independent exercise deferred |
| Phase 2 | Next implementation stage |

[Resource management index](README.md)
