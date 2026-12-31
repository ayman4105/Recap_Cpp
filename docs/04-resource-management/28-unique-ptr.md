# std::unique_ptr — Exclusive Ownership

## Overview

A unique_ptr is a move-only RAII owner. Only one unique_ptr may own a particular dynamically allocated object. Non-owning raw pointers and references may still observe that object.

Use <memory> for smart pointers, and prefer std::make_unique (C++14 and later).

```cpp
#include <iostream>
#include <memory>
#include <utility>

int main()
{
    auto p1 = std::make_unique<int>(100);
    std::cout << *p1 << " | " << p1.get() << '\n';

    auto p2 = std::move(p1);

    if (!p1)
        std::cout << "p1 is nullptr\n";

    *p2 = 200;
    std::cout << *p2 << " | " << p2.get() << '\n';
}
```

Before the move:

```text
p1 (owner) ---> [100]
```

After the move:

```text
p1 ---> nullptr
p2 (owner) ---> [200]  (same allocation)
```

The student's test demonstrated that the allocation's address stays the same after moving and changing its value. An earlier attempt dereferenced the moved-from pointer and produced a segmentation fault. Null dereference is undefined behavior; a crash is one possible result.

## Member functions

| Operation | Effect |
|---|---|
| get() | Returns the stored pointer without transferring ownership |
| reset() | Releases the currently managed object and makes the pointer empty (or adopts a replacement if supplied) |
| release() | Gives up ownership and returns the stored raw pointer without deleting the object |
| std::move(p) | Casts p to an xvalue, enabling a move operation |

Do not delete a pointer returned by get(). The owner's lifetime must cover any use of such a borrowed pointer. If release() is used, the caller must arrange cleanup or transfer ownership to another owner.

## Interview questions

**Q1. Can unique_ptr be copied?**  
No. Its copy operations are deleted to enforce exclusive ownership.

**Q2. Can it be moved?**  
Yes. The destination takes ownership and the source becomes empty.

**Q3. Can more than one pointer point to the same unique_ptr-managed object?**  
Yes. There can be multiple observers, but only one owning unique_ptr.

**Q4. What is the difference between reset and release?**  
reset destroys the owned object using the deleter; release returns the pointer without destroying the object.

**Q5. What happens if the result of release() is discarded?**  
If no other mechanism manages the allocation, it leaks.

**Q6. What happens to a raw pointer obtained from get() when its owner resets?**  
It becomes dangling if the object is destroyed.

## Practice evaluation

Implementation: 9/10. Interview: 9/10. Revisit the distinction between an owner and a non-owning observer.

[Resource management index](README.md)
