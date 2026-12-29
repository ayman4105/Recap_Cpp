# 15 — Polymorphism, Vtable & Vptr

Compile-time polymorphism: overloading مثل functions/operators.
Runtime polymorphism: virtual dispatch حسب النوع الحقيقي للـ object.

```cpp
class Base {
public:
    virtual void f1() { std::cout << "Base f1\n"; }
    void f2() { std::cout << "Base f2\n"; }
};
class Derived : public Base {
public:
    void f1() override { std::cout << "Derived f1\n"; }
    void f2() { std::cout << "Derived f2\n"; }
};
Derived obj;
Base* ptr = &obj;
ptr->f1();
ptr->f2();
obj.f1();
obj.f2();
```
Output:
```text
Derived f1
Base f2
Derived f1
Derived f2
```

override يجعل الـ Compiler يتحقق أن الـ signature فعلًا overrides virtual function. non-virtual call يعتمد على static type.

## Typical implementation
```text
Base* ptr -> Derived object -> vptr -> Derived vtable -> Derived::f1 code
```
Vtable: جدول يحتوي virtual function entries (عادةً عناوين).
Vptr: pointer داخل object يشير للجدول المناسب؛ لا يحتوي قائمة function pointers بنفسه.
C++ standard لا يفرض وجود Vtable/Vptr؛ دي implementation strategy شائعة.
