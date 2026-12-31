# Lvalues and Rvalues

An lvalue identifies an object or function. An rvalue is a prvalue or an xvalue; it often represents a temporary value or an object whose resources may be reused.

```cpp
int x = 10;
int& a = x;          // Valid: lvalue reference
// int& b = 20;      // Invalid: non-const lvalue reference
const int& c = 20;   // Valid: extends the temporary's lifetime
int&& d = 20;        // Valid: rvalue reference
// int&& e = x;      // Invalid: x is an lvalue
int&& f = std::move(x); // Valid: x is cast to an xvalue
```

Include `<utility>` for `std::move`.

A named rvalue reference is itself an lvalue expression when used by name. Binding a reference does not copy or move a resource by itself.

## Interview Questions and Answers

**Q1. What is the difference between a pointer and a reference?**  
A pointer can be null and reseated. A reference must be bound during initialization and cannot be reseated to refer to a different object.

**Q2. Why does a copy constructor usually take const T&?**  
A reference avoids recursively copying the argument to call the constructor. Const allows copying const objects and prevents modification through the parameter.

[Back to index](README.md)
