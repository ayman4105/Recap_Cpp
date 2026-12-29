# 11 — Constructors & Destructors

Constructor يبدأ تهيئة الـ object؛ اسم الـ class وبدون return type. يدعم overloading. Destructor اسمه ~ClassName ويحرر الموارد المملوكة للـ object. في C++17 لا يدعم overload لمجرد اختلاف parameters.

```cpp
#include <iostream>
class Sensor {
    int id;
public:
    Sensor(int id) : id(id) { std::cout << "C" << id << '\n'; }
    ~Sensor() { std::cout << "D" << id << '\n'; }
};
int main() {
    Sensor s1(1);
    { Sensor s2(2); Sensor s3(3); }
    Sensor s4(4);
}
```
Output:
```text
C1
C2
C3
D3
D2
C4
D4
D1
```

Automatic objects في كل scope ينتهي عمرها بعكس ترتيب اكتمال الإنشاء. في الإجابة الأولى نسينا C1 وD1. Dynamic allocation لا يتحرر تلقائيًا لمجرد انتهاء scope للـ raw pointer.

## Interview
Why destructors in reverse order? لأن آخر object تم إنشاؤه في الـ scope ممكن يعتمد على objects اتعملت قبله؛ C++ يضمن هذا الترتيب للـ automatic objects.
