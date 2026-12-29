# 16 — Pure Virtual, Abstract Class & Virtual Destructor

```cpp
class A {
public:
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual ~A() = default;
};
class B : public A {
public: void f1() override {}
};
class C : public B {
public: void f2() override {}
};
```

| Statement | Valid? | Why |
|---|---|---|
| A obj1; | No | Both pure virtual |
| B obj2; | No | f2 still pure |
| C obj3; | Yes | f1 inherited implementation, f2 overridden |
| A* ptr = &obj3; | Yes | Public upcast |
| B* ptr = &obj3; | Yes | Public upcast |

Instantiation = إنشاء object، مش inheritance. Abstract class ممكن يكون لها pointer/reference. Pure virtual قد يكون لها definition خارج class لكنها تظل pure، والـ concrete derived يحتاج final overrider غير pure لكل virtual requirement.

## Virtual destructor

```cpp
A* ptr = new C();
delete ptr;
```

الـ derived destructor ثم base destructors تنفذ بشكل صحيح بسبب virtual destructor. حذف Derived object من خلال Base pointer بدون virtual destructor في الحالة المعتادة C++17 undefined behavior، وقد يؤدي إلى resource leaks. لا تصف النتيجة بأنها مضمونة.

## Project
```cpp
class ILogSink {
public:
    virtual void write(const LogMessage& log) = 0;
    virtual ~ILogSink() = default;
};
```
ILogSink abstract؛ ConsoleSinkImpl concrete بعد تنفيذ write. ونقدر نستخدم ILogSink* لربطه بـ ConsoleSinkImpl أو FileSinkImpl.
