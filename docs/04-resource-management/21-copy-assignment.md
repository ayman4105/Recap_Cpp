# Copy Assignment Operator


```cpp
Sensor& operator=(const Sensor& other)
{
    if (this == &other)
        return *this;

    int* newPtr = new int(*other.ptr);
    delete ptr;
    ptr = newPtr;

    return *this;
}
```

This exercise assumes the source owns a valid integer.

The self-assignment check handles `s = s`. Allocating before deleting preserves the destination if allocation throws. Returning `*this` by reference allows assignment chaining and does not create a new object.

For a single integer, if both allocations are already valid and independent, `*ptr = *other.ptr;` also copies the value correctly and avoids allocating again.

## Interview Questions and Answers

**Q1. Why allocate before deleting in copy assignment?**  
If allocation fails, the original destination resource remains intact.

**Q2. Why return *this from an assignment operator?**  
It returns the destination object by reference, supporting assignment chaining without an additional copy.

**Q3. Why check this == &other?**  
To handle self-assignment safely. In particular, the check avoids destroying a resource before trying to transfer or use that same resource in our move assignment.

**Q4. Does *ptr = *other.ptr copy the address?**  
No. It copies the pointed-to value. Given valid independent allocations, the destination's address remains unchanged.

[Back to index](README.md)
