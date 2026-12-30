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

Instantiation means creating an object, not inheritance. An abstract class can have pointers or references to it. A pure virtual function may have a definition outside the class but remains pure; a concrete derived class needs a non-pure final overrider for each virtual requirement.

## Virtual destructor

```cpp
A* ptr = new C();
delete ptr;
```

The derived destructor followed by the base destructors executes correctly because of the virtual destructor. In the usual C++17 case, deleting a derived object through a base pointer without a virtual destructor is undefined behavior and may cause resource leaks. Do not describe a particular outcome as guaranteed.

## Project
```cpp
class ILogSink {
public:
    virtual void write(const LogMessage& log) = 0;
    virtual ~ILogSink() = default;
};
```
ILogSink is abstract; ConsoleSinkImpl becomes concrete after implementing write. ILogSink* can point to ConsoleSinkImpl or FileSinkImpl.
