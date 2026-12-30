# 02 — Operators, Casting & Integer Promotion

## Logical vs bitwise
- && and ||: logical operators with short-circuit evaluation.
- & and |: bitwise operators; both operands are evaluated. With bool operands they may produce the same result, but without short-circuit evaluation.

```cpp
if (ptr != nullptr && *ptr == 10) { /* Safe if ptr is valid */ }
```
Replacing && with & here may dereference nullptr and cause undefined behavior.

## Integer promotion
```cpp
std::uint8_t a = 250, b = 10;
std::cout << (a + b) << '\n'; // 260: promoted to int
std::uint8_t c = a + b;
std::cout << static_cast<int>(c) << '\n'; // 4
```
The addition is performed as int; storing the result in uint8_t converts it modulo 256. Conversion to unsigned integers is defined by the language; signed arithmetic overflow is not.

## Signed vs Unsigned

Assuming a typical platform with a 32-bit int:

```cpp
std::int8_t a = -1;
std::uint8_t b = 1;
std::int32_t x = -1;
std::uint32_t y = 1;
std::cout << (a < b) << '\n'; // 1
std::cout << (x < y) << '\n'; // 0
```

In the first comparison, both operands become int. In the second, -1 converts to uint32_t = 4294967295. Conversion does not always select the larger type; it depends on conversion rank and the signed type's representable range. int64_t and uint32_t generally both convert to int64_t.

## Casting
static_cast performs an explicit conversion checked at compile time; it does not guarantee that the value fits the destination range. Validate values before narrowing.

## Interview
Predict: int32_t(-5) < uint32_t(10) → false on the platform described above.
