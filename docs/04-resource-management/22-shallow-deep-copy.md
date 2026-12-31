# Shallow Copy and Deep Copy

### Shallow copy

```cpp
ptr = other.ptr;
```

```text
s1.ptr ---+
          +--> [10] at 0x1000
s2.ptr ---+
```

Both pointers store the same address. For two owning raw pointers, this can cause accidental shared changes, a leak of the destination's old allocation, dangling pointers and double deletion. Non-owning pointers may intentionally share an address.

### Deep copy

```cpp
ptr = new int(*other.ptr);
```

```text
s1.ptr ---> [10] at 0x1000
s2.ptr ---> [10] at 0x2000
```

The objects own independent allocations. Changing one value does not change the other. When assigning to an existing owning pointer, release its old allocation safely; the line above alone is not a complete assignment operator.

Addresses are illustrative. Actual addresses vary between runs, and similar-looking hexadecimal addresses can still be distinct.

## Interview Questions and Answers

**Q1. What is shallow copy?**  
For a raw pointer, shallow copying copies the stored address rather than creating an independent copy of the pointed-to resource.

**Q2. What is deep copy?**  
It creates an independent copy of the owned resource, so modifying one object does not affect the other.

**Q3. Does *ptr = *other.ptr copy the address?**  
No. It copies the pointed-to value. Given valid independent allocations, the destination's address remains unchanged.

[Back to index](README.md)
