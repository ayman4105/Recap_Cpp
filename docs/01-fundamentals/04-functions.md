# 04 — Functions & Overloading

A function declaration specifies its name, parameters and return type. A definition contains the implementation body.

```cpp
void print(int x);
void print(float x);
void print(int x, int y);
void print(float x, int y);
```
The compiler selects an overload according to the arguments at compile time. A different return type alone is insufficient:

```cpp
int getData(int x);
float getData(int x); // Error
```

3.5 is a double; 3.5f is a float. With only int and float overloads, calling with a double may be ambiguous.

## Parameter passing
- value: normally an independent copy.
- reference: allows modification of the original object.
- const reference: read access without copying the entire object.
- pointer: pass an address; nullptr is possible.

## Interview
Can functions be overloaded only by return type? No.
