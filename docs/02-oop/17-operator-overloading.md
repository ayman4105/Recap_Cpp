# Bonus — Operator Overloading, friend & ostream

Operator overloading defines the behavior of an existing operator when used with user-defined types.

```cpp
#include <iostream>
#include <fstream>
class Sensor {
    int value = 50;
public:
    friend std::ostream& operator<<(std::ostream& os, const Sensor& s);
};
std::ostream& operator<<(std::ostream& os, const Sensor& s) {
    os << "Sensor value: " << s.value;
    return os;
}
int main() {
    Sensor s;
    std::cout << s << '\n';
    std::ofstream file("log.txt");
    file << s << '\n';
}
```

- friend grants a specific function access to private/protected members; it does not make it a member function.
- os is a reference to the supplied output stream: std::cout or a file stream.
- const Sensor& avoids copying the object and prevents modifying it through the reference.
- return os enables chaining, such as cout << s << 100.
- If cout is used inside the function instead of os, the message goes to the screen even when called as file << s.
- If the return type is void, cout << s is valid, but cout << s << 100 fails because the first result is void.

## Project
The same operator<< formats LogMessage once and is used by ConsoleSinkImpl and FileSinkImpl. Getters are not currently needed just to print the message. The declaration is separated into .hpp and the definition into .cpp to avoid multiple definitions.

## Interview
Why is operator<< a non-member here? Because its left operand is an ostream rather than LogMessage; friend allows access to private fields. Why return ostream&? Chaining and preserving the same stream.
