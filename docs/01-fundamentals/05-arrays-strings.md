# 05 — Arrays & Strings

```cpp
#include <array>
#include <vector>
#include <string>
int a[5]{1,2,3,4,5};
std::array<int,5> b{1,2,3,4,5};
std::vector<int> c{1,2,3,4,5};
char name[] = "CPU";
std::string text = "CPU";
```

| Container | Size | Storage | Bounds check |
|---|---|---|---|
| C array | Fixed | Inline | No at() |
| std::array | Fixed | Inline | at() |
| std::vector | Dynamic | Elements dynamically allocated with default allocator | at() |

The vector object itself may live on the stack, but its elements are typically in dynamic storage. An array is not necessarily on the stack; its location depends on the containing object. std::string manages memory automatically and may store small strings within the object (implementation-dependent).

## Project
A fixed capacity known at compile time suits std::array. The original Phase 04 requires a RingBuffer using vector<optional<T>>; we will follow that requirement even though alternatives are possible.

## Interview
Which container for 100 fixed readings? std::array is a good choice, without dynamic allocation for its elements.
