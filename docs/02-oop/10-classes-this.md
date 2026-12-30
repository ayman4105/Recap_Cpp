# 10 — Classes, Objects, this & Shadowing

A class is a blueprint; an object is an instance with its own state. Non-static data members are separate for each object; function code is not copied for every object. sizeof depends on the data members, padding and implementation overhead such as a vptr for polymorphic types.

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
The parameter hides the member because its scope is closer; the object value does not change.

```cpp
void setValue(int value) {
    this->value = value;
}
```
The this pointer refers to the current object and is available inside non-static member functions. Explicit use is unnecessary when names do not conflict. A static member function has no this pointer.

## Practice example
```cpp
void update(int value) {
    value += 5;
    this->value += value;
}
```
If the member is 10 and update(20) is called, the parameter becomes 25 and the member becomes 35.

| Expression | Meaning |
|---|---|
| this | Pointer to current object |
| *this | Current object (lvalue) |
| this->value | Member access |
| return *this | Can return object reference for chaining |

## Interview
For a class containing int and float, each 4 bytes, sizeof is typically 8 bytes on the usual platform, subject to alignment and padding. Ordinary non-virtual functions do not add per-object space.
