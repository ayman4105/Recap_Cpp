# Circular Ownership with shared_ptr

## Problem

A strong ownership cycle occurs when managed objects own one another through shared_ptr.

```cpp
#include <iostream>
#include <memory>

class B;

class A {
public:
    std::shared_ptr<B> b;
    ~A() { std::cout << "A destroyed\n"; }
};

class B {
public:
    std::shared_ptr<A> a;
    ~B() { std::cout << "B destroyed\n"; }
};

int main()
{
    auto objA = std::make_shared<A>();
    auto objB = std::make_shared<B>();

    objA->b = objB;
    objB->a = objA;
}
```

Before leaving main, each object has two owners. When the local shared_ptr handles are destroyed, each managed object still owns the other.

```text
A --strong owner--> B
A <--strong owner-- B

Strong count: A = 1, B = 1
```

Neither managed object is destroyed by reference counting in this example. The cycle leaks its resources.

## Solution: break the cycle

Change the back-reference to a non-owning weak_ptr.

```cpp
class B {
public:
    std::weak_ptr<A> a;
    ~B() { std::cout << "B destroyed\n"; }
};
```

The rest of the example can remain the same.

```text
A --strong owner--> B
A <--weak observer-- B
```

| Step | A strong count | B strong count |
|---|---:|---:|
| Construct both objects | 1 | 1 |
| Assign links | 1 | 2 |
| objB.reset() | 1 | 1 |
| objA.reset() | 0 | 0 |

When A's last owner is released, A's destructor runs, then its members are destroyed. Its member b releases its ownership of B. If it was B's final owner, B is destroyed as well.

Choose the weak link according to the intended ownership relationship; replacing both links with weak_ptr is not required.

## Interview questions

**Q1. Why does a cycle of shared_ptr prevent automatic cleanup?**  
The strong counts remain nonzero because the objects own each other.

**Q2. Do the local shared_ptr handles get destroyed at scope exit?**  
Yes. However, the managed objects do not necessarily get destroyed at that moment.

**Q3. How can weak_ptr break the cycle?**  
Make one appropriate back-reference non-owning so it does not keep the other object alive.

**Q4. Why can destroying A also destroy B?**  
A's member shared_ptr is destroyed during A's destruction and releases B's ownership. If it was B's final owner, B is destroyed.

## Revision status

Concept and interview tracing covered. Independent implementation of the two-class cycle and its fix was deferred at the student's request. Revisit later; mastery has not yet been demonstrated.

[Resource management index](README.md)
