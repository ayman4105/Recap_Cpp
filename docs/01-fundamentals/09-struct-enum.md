# 09 — Struct & Enum

| Difference | struct | class |
|---|---|---|
| Default member access | public | private |
| Default inheritance | public | private |

Both support OOP, constructors, destructors and virtual functions. Neither keyword itself adds overhead. By convention, struct is used for data holders and class for protecting state. We chose class for this project according to the learner's preference.

```cpp
struct Sensor { int id; float value; };
Sensor s{1,85.5f}; // Aggregate initialization
```

```cpp
enum Severity { INFO, WARNING, CRITICAL };
enum class Level : std::uint8_t { INFO, WARNING, CRITICAL };
Level level = Level::CRITICAL;
// std::uint8_t x = level; // Error
auto x = static_cast<std::uint8_t>(level); // 2
```
enum class is scoped and does not implicitly convert to integers, even to its underlying type. A traditional enum is unscoped and supports integer promotion.

## Project
Phase 01 severity is a string; enum class will be introduced in Phase 03.
