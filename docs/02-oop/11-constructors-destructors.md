# 11 — Constructors & Destructors

A constructor initializes an object; it has the class name and no return type. Constructors support overloading. A destructor is named ~ClassName and releases resources owned by the object. In C++17, destructors cannot be overloaded by changing parameters.

```cpp
#include <iostream>
class Sensor {
    int id;
public:
    Sensor(int id) : id(id) { std::cout << "C" << id << '\n'; }
    ~Sensor() { std::cout << "D" << id << '\n'; }
};
int main() {
    Sensor s1(1);
    { Sensor s2(2); Sensor s3(3); }
    Sensor s4(4);
}
```
Output:
```text
C1
C2
C3
D3
D2
C4
D4
D1
```

Automatic objects in a scope are destroyed in reverse order of completed construction. The first answer omitted C1 and D1. Dynamically allocated memory is not automatically freed when a raw pointer leaves scope.

## Interview
Why are destructors called in reverse order? Objects created later may depend on earlier objects; C++ guarantees this destruction order for automatic objects.
