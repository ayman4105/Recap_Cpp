# 03 — Conditions & Loops

## CPU Usage Analyzer

Starting exercise: read CPU usage and classify it. Thresholds: greater than 90 is CRITICAL; greater than 75 is WARNING; otherwise INFO, within the valid range of 0–100.

```cpp
#include <iostream>
#include <cmath>
int main() {
    double usage{};
    if (!(std::cin >> usage) || !std::isfinite(usage) || usage < 0 || usage > 100)
        std::cout << "INVALID\n";
    else if (usage > 90)
        std::cout << "CRITICAL\n";
    else if (usage > 75)
        std::cout << "WARNING\n";
    else
        std::cout << "INFO\n";
}
```

The ordering of else if simplifies comparisons without repeating range boundaries. The first attempt used int, 95 instead of 90, and & instead of &&.

| Input | Expected |
|---|---|
| -5, 105 | INVALID |
| 25, 75 | INFO |
| 75.5, 90 | WARNING |
| 95.5, 100 | CRITICAL |

## Loops — quick recap

```cpp
for (int i = 0; i < 5; ++i) { /* Repeat 5 times */ }
while (condition) { /* Check before execution */ }
do { /* Execute at least once */ } while (condition);
```

break exits the nearest loop or switch; continue advances to the next iteration. This topic was reviewed as part of the fundamentals without a dedicated exercise for every loop type.
