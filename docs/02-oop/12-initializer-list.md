# 12 — Member Initializer List

```cpp
class Sensor {
    int id;
public:
    Sensor(int id) : id(id) {}
};
```
Initializer list تهيئ الـ member قبل جسم الـ constructor. Assignment داخل الجسم تعديل بعد مرحلة التهيئة، وقد يعني إنشاء ثم assignment لو الـ member object له constructor.

## حالات مهمة

1. const member: لا ينفع assignment بعد التهيئة؛ استخدم initializer list أو default member initializer.
2. Reference member: لازم يرتبط عند التهيئة؛ assignment بعد كده يغيّر القيمة المشار إليها، لا الـ binding.
3. Member without default constructor: لازم تمرر arguments لإنشاء الـ member.
4. Base without default constructor: لازم تهيئ base subobject بالـ constructor المناسب.

```cpp
class Sensor {
    const int id;
    int& value;
public:
    Sensor(int id, int& value) : id(id), value(value) {}
};
```

ترتيب تهيئة الـ members حسب ترتيب إعلانها في الـ class، وليس ترتيب كتابتها في initializer list.

## Interview
Member initializer list تُستخدم مع constructors، وليست syntax لـ setter العادي.
