# 13 — Encapsulation & Abstraction

Encapsulation: تجميع البيانات والسلوك داخل class والتحكم في الوصول وحماية state/invariants.
Abstraction: تقديم واجهة بسيطة وإخفاء تفاصيل التنفيذ غير المهمة للمستخدم.

```cpp
class CpuSensor {
    float usage = 0;
public:
    void setUsage(float v) { if (v >= 0 && v <= 100) usage = v; }
    float getUsage() const { return usage; }
};
```

مثال Abstraction: المستخدم ينادي log(message) من غير تفاصيل formatting/routing/storage. لا يشترط virtual أو pure virtual لتحقيق abstraction؛ std::vector::push_back مثال.

| Access | Own class | Derived (ordinary public inheritance) | External code |
|---|---|---|---|
| public | Yes | Yes | Yes |
| protected | Yes | Yes | No |
| private | Yes | No direct access | No |

Friend access استثناء صريح. protected access له قيود إضافية عند الوصول عبر objects؛ مش مقتصر على أول derived class.

## Project
LogMessage private members + friend محددة لطباعة الرسالة. ILogSink interface تخفي تفاصيل الكتابة.
