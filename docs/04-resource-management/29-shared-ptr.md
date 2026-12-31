# std::shared_ptr — Shared Ownership

## Overview

A shared_ptr allows multiple owners to share responsibility for one managed object. The shared owners share a control block that tracks strong ownership, weak observers, and resource cleanup information.

Copying a shared_ptr copies a handle and increases the strong count; it does not deep-copy the managed object. Moving transfers an existing handle without creating another owner.

## Practical exercise

```cpp
#include <iostream>
#include <memory>

int main()
{
    auto p = std::make_shared<int>(100);
    auto p2 = p;
    auto p3 = p2;

    std::cout << *p << " | " << *p2 << " | " << *p3 << '\n';
    std::cout << p.get() << " | " << p2.get() << " | " << p3.get() << '\n';
    std::cout << p.use_count() << '\n';

    *p2 = 200;
    std::cout << *p << " | " << *p2 << " | " << *p3 << '\n';

    p.reset();
    std::cout << p2.use_count() << '\n';

    p2.reset();
    std::cout << p3.use_count() << '\n';

    p3.reset();
}
```

Expected output (addresses will vary):

```text
100 | 100 | 100
0x1000 | 0x1000 | 0x1000
3
200 | 200 | 200
2
1
```

When the last shared owner releases ownership, the managed object is destroyed. Weak observers may keep the control block alive, and a make_shared allocation may remain reserved until the last weak observer is gone.

## Copy, move, and raw observers

```cpp
auto a = std::make_shared<int>(10);
auto b = a;
auto c = std::move(b);
int* d = a.get();
```

| Handle | State | Ownership | Strong count reported |
|---|---|---|---|
| a | Points to the object | Owner | 2 |
| b | nullptr | None | 0 |
| c | Points to the object | Owner | 2 |
| d | Points to the object | Observer | Not applicable |

## Incorrect construction: two control blocks

```cpp
// Incorrect: do not run.
int* raw = new int(100);
std::shared_ptr<int> a(raw);
std::shared_ptr<int> b(raw);
```

Each independently constructed shared_ptr has a separate control block. Both believe they independently own the same allocation, risking double deletion and undefined behavior.

Correct:

```cpp
auto a = std::make_shared<int>(100);
auto b = a;
```

Both handles belong to the same ownership group.

## Interview questions

**Q1. When is the managed object destroyed?**  
When the last strong owner releases it, through reset, assignment, or destruction.

**Q2. Does copying a shared_ptr create a deep copy?**  
No. It shares ownership of the same object.

**Q3. Does moving a shared_ptr increase its strong count?**  
Move construction transfers ownership and leaves the source empty; it does not add an owner. Move assignment can also release the destination's previous ownership.

**Q4. Does get() increase the strong count?**  
No. The raw pointer is a non-owning observer.

**Q5. Why must shared_ptr handles be copied from an existing owner rather than independently constructed from its raw pointer?**  
Copying shares the existing control block. Independent construction from the same address creates separate ownership groups, risking double deletion.

**Q6. Does shared_ptr automatically make the pointed-to object thread-safe?**  
No. Ownership accounting does not synchronize access to the managed object's data.

## Practice evaluation

Implementation: 10/10. Initial interview: 6.5/10. Follow-up ownership table: 9/10. Review move operations and control blocks.

[Resource management index](README.md)
