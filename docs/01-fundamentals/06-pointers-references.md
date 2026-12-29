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
Final a=100, b=50. الـ reference alias للمتغير، لا يعاد ربطه بعد التهيئة.

في المشروع write(const LogMessage& log) يمنع نسخ الرسالة وتعديلها من خلال هذا الـ reference.

## Interview
Why can a pointer be reseated but a reference cannot? pointer يحمل عنوانًا قابلًا للتعديل؛ reference يظل مرتبطًا بالشيء الذي تم تهيئته به.
