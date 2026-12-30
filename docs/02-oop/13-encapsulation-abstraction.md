# 13 — Encapsulation & Abstraction

Encapsulation: group data and behavior within a class, control access and protect state and invariants.
Abstraction: provide a simple interface and hide implementation details that the user does not need.

```cpp
class CpuSensor {
    float usage = 0;
public:
    void setUsage(float v) { if (v >= 0 && v <= 100) usage = v; }
    float getUsage() const { return usage; }
};
```

Abstraction example: the caller invokes log(message) without knowing the formatting, routing and storage details. Virtual or pure virtual functions are not required for abstraction; std::vector::push_back is an example.

| Access | Own class | Derived (ordinary public inheritance) | External code |
|---|---|---|---|
| public | Yes | Yes | Yes |
| protected | Yes | Yes | No |
| private | Yes | No direct access | No |

Friend access is an explicit exception. Protected access has additional restrictions when accessing members through objects; it is not limited to the first derived class.

## Project
LogMessage uses private members and a specific friend function to format messages. ILogSink hides the details of writing.
