# 02 — Operators, Casting & Integer Promotion

## Logical vs bitwise
- && و||: logical operators مع short-circuit.
- & و|: bitwise operators؛ يتم تقييم الطرفين. على bool قد تعطي نفس النتيجة لكن بدون short-circuit.

```cpp
if (ptr != nullptr && *ptr == 10) { /* Safe if ptr is valid */ }
```
استبدال && بـ & هنا قد يؤدي إلى dereference لـ nullptr وUndefined Behavior.

## Integer promotion
```cpp
std::uint8_t a = 250, b = 10;
std::cout << (a + b) << '\n'; // 260: promoted to int
std::uint8_t c = a + b;
std::cout << static_cast<int>(c) << '\n'; // 4
```
العملية الأولى int؛ التخزين في uint8_t يحول الناتج modulo 256. التحويل إلى unsigned محدد في اللغة؛ signed arithmetic overflow ليس كذلك.

## Signed vs Unsigned

بافتراض المنصة المعتادة ذات int 32-bit:

```cpp
std::int8_t a = -1;
std::uint8_t b = 1;
std::int32_t x = -1;
std::uint32_t y = 1;
std::cout << (a < b) << '\n'; // 1
std::cout << (x < y) << '\n'; // 0
```

الأولى الاتنين int. الثانية -1 يتحول إلى uint32_t = 4294967295. التحويل ليس دائمًا للنوع الأكبر بالحجم؛ يعتمد على conversion rank وقدرة النوع signed على تمثيل المجال. int64_t مع uint32_t عادةً يتحولان إلى int64_t.

## Casting
static_cast للتحويل الصريح المعروف وقت الـ Compile؛ لا يضمن أن القيمة ضمن المجال. راجع القيم قبل narrowing.

## Interview
Predict: int32_t(-5) < uint32_t(10) → false على المنصة المذكورة.
