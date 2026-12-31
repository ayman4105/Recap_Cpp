# Copy Constructor

| Operation | Example | Purpose |
|---|---|---|
| Copy constructor | `Sensor s2 = s1;` | Initialize a new object from an existing one |
| Copy constructor | `Sensor s2(s1);` | Directly initialize a new object |
| Copy assignment | `s2 = s1;` | Assign to an already constructed object |

### Copy constructor

```cpp
Sensor(const Sensor& other) : ptr(new int(*other.ptr)) {}
```

- Reference: avoid copying the argument and recursive construction.
- Const: do not modify the source through this reference; accept const objects.
- Initializer list: initialize the pointer directly.
- New allocation: copy the value into independent storage.



## Interview Questions and Answers

**Q1. What is the difference between copy construction and copy assignment?**  
Copy construction initializes a new object. Copy assignment changes an existing object, which may already own a resource.

**Q2. Does copy assignment create another object that needs a destructor?**  
Not necessarily. Our assignment operator changes the existing destination, so it does not add another Sensor destructor call.

**Q3. What is shallow copy?**  
For a raw pointer, shallow copying copies the stored address rather than creating an independent copy of the pointed-to resource.

**Q4. What is deep copy?**  
It creates an independent copy of the owned resource, so modifying one object does not affect the other.

**Q5. Why does a copy constructor usually take const T&?**  
A reference avoids recursively copying the argument to call the constructor. Const allows copying const objects and prevents modification through the parameter.

[Back to index](README.md)
