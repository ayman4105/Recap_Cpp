# Move Semantics

Move semantics allow a resource to be transferred instead of duplicated.

### Move constructor

```cpp
Sensor(Sensor&& other) noexcept : ptr(other.ptr)
{
    other.ptr = nullptr;
}
```

```text
Before: s1.ptr ---> [10]

After:  s1.ptr ---> nullptr
        s2.ptr ---> [10] (same allocation)
```

### Move assignment

```cpp
Sensor& operator=(Sensor&& other) noexcept
{
    if (this == &other)
        return *this;

    delete ptr;
    ptr = other.ptr;
    other.ptr = nullptr;
    return *this;
}
```

```text
Before: s1.ptr ---> [10]
        s2.ptr ---> [20]

After:  s1.ptr ---> nullptr
        s2.ptr ---> [10]
        [20] released
```

The move constructor creates an object that has no previous resource to release. Move assignment operates on an existing object and therefore releases its old resource first.

`std::move()` casts an expression to an rvalue reference (an xvalue for an object). It does not transfer resources itself. The selected move constructor or move assignment operator performs that transfer.

`noexcept` expresses that no exception may escape the function. It also helps standard containers select efficient move operations when appropriate.

## Interview Questions and Answers

**Q1. Why set the source pointer to nullptr after moving?**  
To leave a clearly empty source and avoid two owners deleting the same allocation.

**Q2. Is delete nullptr safe?**  
Yes. Deleting a null pointer has no effect on an owned object; no object is destroyed.

**Q3. Does std::move() perform the move?**  
No. It enables move overload selection by casting the expression; the selected operation determines whether and how resources move.

**Q4. Why use noexcept on a move constructor?**  
It documents the non-throwing contract and can enable standard containers to prefer moving elements over copying them during reallocation.

[Back to index](README.md)
