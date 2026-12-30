# 12 — Member Initializer List

```cpp
class Sensor {
    int id;
public:
    Sensor(int id) : id(id) {}
};
```
An initializer list initializes members before the constructor body. Assignment in the body modifies them after initialization and may involve construction followed by assignment for class-type members.

## Important cases

1. const member: cannot be assigned after initialization; use an initializer list or a default member initializer.
2. Reference member: must be bound during initialization; later assignment changes the referenced value, not the binding.
3. Member without a default constructor: pass arguments to construct the member.
4. Base without a default constructor: initialize the base subobject with the appropriate constructor.

```cpp
class Sensor {
    const int id;
    int& value;
public:
    Sensor(int id, int& value) : id(id), value(value) {}
};
```

Members are initialized in their declaration order in the class, not the order written in the initializer list.

## Interview
A member initializer list belongs to constructors; it is not valid syntax for an ordinary setter.
