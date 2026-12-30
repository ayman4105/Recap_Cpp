# 01 — Data Types & Input/Output

## Concept

Type selection depends on the value range and precision, not just size. On Ubuntu/GCC, int and float are commonly 4 bytes, but sizes depend on the platform. Fixed-width types from <cstdint> are available when the platform supports the requested width.

| Type | Typical range/use |
|---|---|
| std::int8_t | -128 to 127 |
| std::uint8_t | 0 to 255 |
| std::int16_t | -32768 to 32767 |
| std::uint16_t | 0 to 65535 |
| std::int32_t | -2147483648 to 2147483647 |
| std::uint32_t | 0 to 4294967295 |
| float / double | Fractional measurements; double generally more precision |

## int8_t and streams

On GCC, int8_t and uint8_t are typically aliases for signed/unsigned char, so streams may read or print a character rather than a number.

```cpp
#include <iostream>
#include <cstdint>
int main() {
    std::int8_t x{};
    std::cin >> x; // Input 95 reads character '9'
    std::cout << x << '\n'; // 9
    std::cout << static_cast<int>(x) << '\n'; // 57 on ASCII
}
```

Read into an int first, check the range, then use static_cast if the smaller type is needed. Use float or double for fractional CPU readings. Check whether cin succeeded before using the value.

## Interview

- Why does uint8_t print a character? It is normally an alias for a character type on this platform.
- How to output the numeric value? static_cast<int>(value).
- Why use float for CPU usage? Readings may contain fractional values.
