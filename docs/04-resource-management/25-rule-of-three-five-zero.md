# Rule of Three, Five and Zero

These are design guidelines, not compulsory language rules.

| Rule | Special member functions to consider |
|---|---|
| Rule of Three | Destructor, copy constructor, copy assignment |
| Rule of Five | Rule of Three plus move constructor and move assignment |
| Rule of Zero | No manually declared resource-management special members; use members that manage themselves |

If the class needs custom resource management, consider the appropriate behavior of all five functions. They can be implemented, defaulted when correct, or deleted when the operation should not be allowed.

### Rule of Zero example

```cpp
#include <vector>

class Sensor {
private:
    std::vector<int> data;

public:
    explicit Sensor(int value) : data{value} {}
};
```

The vector manages its own storage and supports copy and move. The compiler-generated special members of Sensor use those operations. A parameterized constructor is compatible with the Rule of Zero.

A move-only RAII wrapper can prohibit copying by declaring its copy constructor and copy assignment operator as deleted.

## Interview Questions and Answers

**Q1. What are the Rule of Three and Rule of Five?**  
The Rule of Three considers destructor, copy constructor and copy assignment. The Rule of Five includes move constructor and move assignment.

**Q2. Why prefer the Rule of Zero?**  
Resource management is delegated to existing RAII types, reducing custom code and opportunities for ownership bugs.

**Q3. Can a Rule of Zero class have a parameterized constructor?**  
Yes. The guideline concerns custom resource-management special member functions, not ordinary constructors.

**Q4. Which design rule applies to our exercise and LogMessage?**  
The manually owning Sensor exercise implements the Rule of Five. LogMessage uses resource-managing strings and follows the Rule of Zero approach.

[Back to index](README.md)
