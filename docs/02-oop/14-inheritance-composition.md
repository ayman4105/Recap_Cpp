# 14 — Inheritance & Composition

Inheritance: IS-A relationship; ConsoleSinkImpl is an ILogSink.
Composition: HAS-A relationship; LogManager has a buffer.

| Base member | public inheritance | protected inheritance | private inheritance |
|---|---|---|---|
| public | public | protected | private |
| protected | protected | protected | private |
| private | No direct access | No direct access | No direct access |

The private members of Base remain in the base subobject, but the derived class cannot access them directly.

```cpp
class Base {
public: int x = 10;
protected: int y = 20;
};
class Child : protected Base {
public: int sum() const { return x + y; }
};
class GrandChild : public Child {
public: int sum2() const { return x + y; }
};
```

Child and GrandChild can access both members; external code cannot access obj.x. If protected inheritance is replaced with private inheritance, Child can access them but GrandChild cannot directly. Public inheritance at the next level does not restore private access to public.

## Interview
What is the difference between inheritance and composition? IS-A vs HAS-A. Do not use inheritance merely for code reuse when the relationship is unsuitable.
