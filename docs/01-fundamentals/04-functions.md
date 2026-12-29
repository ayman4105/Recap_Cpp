# 04 — Functions & Overloading

Function declaration تحدد الاسم والـ parameters والـ return type. Definition تحتوي جسم التنفيذ.

```cpp
void print(int x);
void print(float x);
void print(int x, int y);
void print(float x, int y);
```
الـ Compiler يختار الـ overload حسب الـ arguments وقت compilation. اختلاف الـ return type وحده غير كافٍ:

```cpp
int getData(int x);
float getData(int x); // Error
```

3.5 نوعها double، و3.5f نوعها float. مع overloads int/float فقط، استدعاء double قد يكون ambiguous.

## Parameter passing
- value: نسخة مستقلة عادةً.
- reference: تعديل الأصل ممكن.
- const reference: قراءة دون نسخ الكائن الكامل.
- pointer: مرر عنوانًا؛ القيمة nullptr ممكنة.

## Interview
Can functions be overloaded only by return type? No.
