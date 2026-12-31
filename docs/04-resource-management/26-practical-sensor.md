# Practical Exercise — Sensor Class

This is the raw-pointer exercise implemented during revision, with a consistent class name and const-qualified read-only methods. It demonstrates the Rule of Five. The methods that dereference ptr require a non-null pointer; the example only uses them on objects that still own a value.

```cpp
#include <iostream>
#include <utility>

class Sensor {
private:
    int* ptr;

public:
    explicit Sensor(int value) : ptr(new int(value)) {}

    void setValue(int value)
    {
        *ptr = value;
    }

    int getValue() const
    {
        return *ptr;
    }

    void display() const
    {
        std::cout << "Value: " << *ptr
                  << " | Address: " << ptr << '\n';
    }

    Sensor(const Sensor& other)
        : ptr(new int(*other.ptr))
    {
    }

    Sensor& operator=(const Sensor& other)
    {
        if (this == &other)
            return *this;

        int* newPtr = new int(*other.ptr);
        delete ptr;
        ptr = newPtr;
        return *this;
    }

    Sensor(Sensor&& other) noexcept : ptr(other.ptr)
    {
        other.ptr = nullptr;
    }

    Sensor& operator=(Sensor&& other) noexcept
    {
        if (this == &other)
            return *this;

        delete ptr;
        ptr = other.ptr;
        other.ptr = nullptr;
        return *this;
    }

    ~Sensor()
    {
        delete ptr;
    }
};

int main()
{
    Sensor s1(10);
    Sensor s2 = s1;

    s2.setValue(50);
    s1.display();
    s2.display();

    Sensor s3(30);
    s3 = s1;

    Sensor s4 = std::move(s1);
    s3 = std::move(s2);

    s3.display();
    s4.display();
}
```

### Build and test

Save the code as `sensor.cpp`:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic sensor.cpp -o sensor
./sensor
```

Expected values: 10, 50, 50, 10. Addresses of independently allocated live integers differ, while moving preserves the transferred address.

Optional memory checking on Linux:

```bash
g++ -std=c++17 -g -fsanitize=address,undefined -fno-omit-frame-pointer sensor.cpp -o sensor_check
./sensor_check
```

### Important limitation: moved-from objects

After a move, the source's ptr is nullptr. Destruction and reassignment from a valid source are safe, but getValue(), setValue(), display(), and copying from that moved-from object are unsafe in this exercise. A more robust class should define its empty-state behavior, check or handle nullptr where appropriate, and maintain its invariants. In production, prefer an ordinary value member for a single integer or an appropriate RAII type rather than managing a raw owning pointer.

## Final interview exercise

Predict the operation counts without running the code. Use the Sensor implementation above.

```cpp
int main()
{
    Sensor s1(10);
    Sensor s2 = s1;

    Sensor s3(30);
    s3 = s1;

    Sensor s4 = std::move(s1);
    s3 = std::move(s2);
}
```

<details>
<summary>Answer key</summary>

| Question | Answer |
|---|---|
| Parameterized constructor calls | 2 |
| Copy constructor calls | 1 |
| Copy assignment calls | 1 |
| Move constructor calls | 1 |
| Move assignment calls | 1 |
| Sensor destructor calls | 4 |
| Dynamic integer allocations | 4 |
| Objects containing nullptr before scope exit | s1 and s2 |
| Values in s3 and s4 | 10 and 10 |
| Resource transfer performed by std::move itself? | No |

The fourth allocation occurs inside the copy assignment operator. The move operations allocate no additional integers. All four integer allocations are released by assignment or destruction.

</details>

## Interview Questions and Answers

**Q1. What is the difference between copy construction and copy assignment?**  
Copy construction initializes a new object. Copy assignment changes an existing object, which may already own a resource.

**Q2. Does copy assignment create another object that needs a destructor?**  
Not necessarily. Our assignment operator changes the existing destination, so it does not add another Sensor destructor call.

**Q3. Why allocate before deleting in copy assignment?**  
If allocation fails, the original destination resource remains intact.

**Q4. Why return *this from an assignment operator?**  
It returns the destination object by reference, supporting assignment chaining without an additional copy.

**Q5. Why check this == &other?**  
To handle self-assignment safely. In particular, the check avoids destroying a resource before trying to transfer or use that same resource in our move assignment.

**Q6. Why set the source pointer to nullptr after moving?**  
To leave a clearly empty source and avoid two owners deleting the same allocation.

**Q7. Does std::move() perform the move?**  
No. It enables move overload selection by casting the expression; the selected operation determines whether and how resources move.

[Back to index](README.md)
