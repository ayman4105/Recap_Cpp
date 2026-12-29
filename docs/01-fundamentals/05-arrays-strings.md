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

الـ vector object نفسه قد يكون على stack، لكن الـ elements عادةً في dynamic storage. الـ array مش شرط stack؛ مكانها يتبع مكان الـ object. std::string تدير الذاكرة تلقائيًا وقد تخزن النص القصير داخل object (implementation-dependent).

## Project
Fixed capacity مع حجم معروف compile-time يناسب std::array. المشروع الأصلي Phase 04 يطلب RingBuffer يستخدم vector<optional<T>>؛ نلتزم بمتطلبه حتى لو اختيارات أخرى ممكنة.

## Interview
Which container for 100 fixed readings? std::array اختيار جيد، بدون dynamic allocation للعناصر.
