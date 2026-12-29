# 03 — Conditions & Loops

## CPU Usage Analyzer

تمرين البداية: قراءة CPU usage وتصنيفها. Thresholds: أكثر من 90 CRITICAL؛ أكثر من 75 WARNING؛ غير ذلك INFO، والمجال 0–100.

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

ترتيب else if يخلي المقارنات أبسط من تكرار حدود المجال. في المحاولة الأولى كان النوع int والحد 95 بدل 90 واستخدام & بدل &&.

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

break ينهي أقرب Loop أو switch؛ continue ينتقل للتكرار التالي. Topic راجعناه ضمن الأساسيات دون تمرين مستقل على كل نوع Loop.
