# 08 — const, constexpr, static, volatile

- const: prevents modification through a name or access path; initialization may happen at runtime.
- constexpr: a variable requires a constant expression for initialization; a constexpr function may execute at compile time or runtime depending on the call.
- static local: retains its value for the program's lifetime; static at namespace scope controls linkage. Static class members belong to the class.
- volatile: preserves volatile accesses in accordance with language semantics; useful for memory-mapped I/O, but provides neither atomicity nor thread safety.

```cpp
int a=10, b=20;
const int* p1=&a;
int* const p2=&a;
const int* const p3=&a;
```

| Pointer | Modify through *p | Reassign p |
|---|---|---|
| p1 | No | Yes |
| p2 | Yes | No |
| p3 | No | No |

```cpp
void counter() {
    static int count = 0;
    ++count;
}
```

## Interview
Does volatile replace mutex or atomic? No.
Difference between const and constexpr? const does not imply compile-time evaluation; a constexpr variable requires a constant expression.
