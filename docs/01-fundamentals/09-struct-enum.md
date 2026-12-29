# 09 — Struct & Enum

| Difference | struct | class |
|---|---|---|
| Default member access | public | private |
| Default inheritance | public | private |

كلاهما يدعم OOP وconstructors وdestructors وvirtual functions. لا يوجد overhead بسبب اختلاف الكلمة نفسها. convention: struct للـ data holder وclass لحماية state؛ اختيارنا في المشروع class لرغبة المتعلم.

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
enum class scoped، ومفيش implicit conversion لأعداد حتى لو نفس underlying type. enum التقليدي غير scoped ويدعم integer promotion.

## Project
Phase 01 severity is string؛ enum class هييجي في Phase 03.
