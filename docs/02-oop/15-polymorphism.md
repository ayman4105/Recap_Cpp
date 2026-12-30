# 15 — Polymorphism, Vtable & Vptr

Compile-time polymorphism: overloading, such as function or operator overloading.
Runtime polymorphism: virtual dispatch according to the dynamic type of the object.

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

override makes the compiler verify that the signature overrides a virtual function. A non-virtual call depends on the static type.

## Typical implementation
```text
Base* ptr -> Derived object -> vptr -> Derived vtable -> Derived::f1 code
```
Vtable: a table containing virtual function entries (typically addresses).
Vptr: a pointer inside an object that refers to the appropriate table; it does not itself contain a list of function pointers.
The C++ standard does not mandate Vtable/Vptr; they are a common implementation strategy.
