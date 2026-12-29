# 14 — Inheritance & Composition

Inheritance: IS-A relationship؛ ConsoleSinkImpl is an ILogSink.
Composition: HAS-A relationship؛ LogManager has a buffer.

| Base member | public inheritance | protected inheritance | private inheritance |
|---|---|---|---|
| public | public | protected | private |
| protected | protected | protected | private |
| private | No direct access | No direct access | No direct access |

الـ private members في Base تظل موجودة في base subobject، لكن الـ derived لا يصل إليها مباشرة.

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

Child وGrandChild يقدروا يوصلوا للاتنين؛ external code لا يقدر obj.x. لو بدلنا protected inheritance بـ private، Child يقدر، لكن GrandChild لا يقدر مباشرة. الوراثة public في الجيل التالي لا تعيد الـ private إلى public.

## Interview
What is the difference between inheritance and composition? IS-A vs HAS-A، ولا تستخدم inheritance لمجرد إعادة استخدام الكود لو العلاقة مش مناسبة.
