# 06 — Pointers & References

| Pointer | Reference |
|---|---|
| int* p = &x | int& r = x |
| Can be nullptr | Valid reference must refer to an object/function |
| Can be reassigned | Cannot be reseated |
| *p | Direct access |
| Pointer arithmetic within valid array bounds | No reference arithmetic |

```cpp
int a = 10, b = 20;
int* p = &a;
int& r = a;
p = &b; // Change address
r = b;  // Copy value into a
*p = 50;
r = 100;
```
Final a=100, b=50. A reference is an alias for a variable and cannot be reseated after initialization.

In the project, write(const LogMessage& log) avoids copying the message and prevents modifying it through that reference.

## Interview
Why can a pointer be reseated but a reference cannot? A pointer holds an address that can change; a reference remains bound to the entity with which it was initialized.
