# Bonus — Operator Overloading, friend & ostream

Operator overloading يحدد سلوك operator موجود مع user-defined types.

```cpp
#include <iostream>
#include <fstream>
class Sensor {
    int value = 50;
public:
    friend std::ostream& operator<<(std::ostream& os, const Sensor& s);
};
std::ostream& operator<<(std::ostream& os, const Sensor& s) {
    os << "Sensor value: " << s.value;
    return os;
}
int main() {
    Sensor s;
    std::cout << s << '\n';
    std::ofstream file("log.txt");
    file << s << '\n';
}
```

- friend تمنح function محددة صلاحية الوصول للـ private/protected؛ ليست member function.
- os reference للـ output stream الذي تم تمريره: std::cout أو file.
- const Sensor& يمنع نسخ الـ Object والتعديل عليه عبر الـ reference.
- return os يسمح بـ chaining مثل cout << s << 100.
- لو استخدمنا cout داخل الـ function بدل os، الرسالة تذهب للشاشة حتى لو الاستدعاء file << s.
- لو return type void فـ cout << s صالح، لكن cout << s << 100 يفشل لأن الناتج void.

## Project
نفس operator<< ينسق LogMessage مرة واحدة ويستخدمه ConsoleSinkImpl وFileSinkImpl. لا نحتاج Getters حاليًا لمجرد الطباعة. تم اختيار فصل declaration في .hpp وdefinition في .cpp لتجنب multiple definition.

## Interview
Why is operator<< a non-member here? لأن left operand هو ostream وليس LogMessage؛ friend يسمح بالوصول للـ private fields. Why return ostream&? Chaining and preserving the same stream.
