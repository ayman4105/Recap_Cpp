# 10 — Classes, Objects, this & Shadowing

Class هو blueprint؛ Object هو instance له state مستقل. الـ non-static data members منفصلة لكل object؛ الكود الخاص بالـ functions مش نسخة لكل object. sizeof يعتمد على data members وpadding والـ implementation overhead مثل vptr للأنواع polymorphic.

```cpp
class Sensor {
    int value = 10;
public:
    void setValue(int value) {
        value = value; // Parameter is assigned to itself
    }
    int getValue() const { return value; }
};
```
الـ parameter يخفي الـ member بسبب nearest scope؛ قيمة الـ object لا تتغير.

```cpp
void setValue(int value) {
    this->value = value;
}
```
this pointer يشير للـ object الحالي، ومتاح داخل non-static member functions. مش لازم تكتبه لو الأسماء مش متعارضة. static member function ليس لديها this.

## مثال التدريب
```cpp
void update(int value) {
    value += 5;
    this->value += value;
}
```
لو member=10 وupdate(20)، parameter=25 والـ member=35.

| Expression | Meaning |
|---|---|
| this | Pointer to current object |
| *this | Current object (lvalue) |
| this->value | Member access |
| return *this | Can return object reference for chaining |

## Interview
sizeof class فيه int وfloat حجم كل واحد 4 bytes: غالبًا 8 bytes على المنصة المعتادة، مع مراعاة alignment/padding. Ordinary non-virtual functions لا تضيف مساحة لكل object.
