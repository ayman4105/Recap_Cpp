# Pointer and Memory Ownership

### Address versus value

```cpp
int a = 10;
int b = 20;

int* p1 = &a;
int* p2 = &b;
```

| Expression | Meaning |
|---|---|
| `p1` | Address stored in the pointer |
| `*p1` | Value at that address |
| `&p1` | Address of the pointer variable itself |
| `p2 = p1` | Copy an address |
| `*p2 = *p1` | Copy a value into an existing object |

Copying values:

```cpp
*p2 = *p1;
*p2 = 50;
```

```text
p1 ---> a [10]
p2 ---> b [50]
```

Copying addresses instead (starting again from the original declarations):

```cpp
p2 = p1;
*p2 = 50;
```

```text
p1 ---+
      +--> a [50]
p2 ---+

           b [20]
```

The variable `b` remains alive even though neither pointer refers to it.

### Memory errors

| Error | Meaning |
|---|---|
| Memory leak | An acquired resource is not released when it is no longer needed |
| Dangling pointer | A pointer refers to an object whose lifetime has ended |
| Double free | Attempting to release an allocation that has already been released |
| Null dereference | Dereferencing a null pointer; undefined behavior |

```cpp
int x = 50;
int* p = &x;
p = nullptr;
// x is still 50.
```

In contrast, assigning nullptr to the only owning raw pointer returned by new without deleting its allocation causes a memory leak. The leak itself is not undefined behavior.

## Interview Questions and Answers

**Q1. Does *ptr = *other.ptr copy the address?**  
No. It copies the pointed-to value. Given valid independent allocations, the destination's address remains unchanged.

**Q2. Is delete nullptr safe?**  
Yes. Deleting a null pointer has no effect on an owned object; no object is destroyed.

[Back to index](README.md)
