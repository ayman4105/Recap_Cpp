# 08 — const, constexpr, static, volatile

- const: يمنع التعديل عبر الاسم أو الـ access path؛ يمكن التهيئة وقت Runtime.
- constexpr: المتغير يجب تهيئته بـ constant expression؛ constexpr function قد تعمل compile-time أو runtime حسب الاستدعاء.
- static local: يحتفظ بقيمته طوال عمر البرنامج؛ static at namespace scope controls linkage. static class members مرتبطة بالـ class.
- volatile: يمنع حذف/دمج volatile accesses بطريقة تخالف semantics؛ مفيد مع memory-mapped I/O لكنه لا يحقق atomicity أو thread safety.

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
Difference between const and constexpr? const لا يعني compile-time، constexpr variable يتطلب constant expression.
