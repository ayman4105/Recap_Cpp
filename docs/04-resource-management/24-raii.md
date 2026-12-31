# Resource Acquisition Is Initialization (RAII)

**Resource Acquisition Is Initialization.**

RAII ties ownership of a resource to the lifetime of an object. The resource is acquired during initialization or through an owning RAII object, and is automatically released when that object's lifetime ends.

### Without RAII

```cpp
void process()
{
    int* ptr = new int(10);

    if (*ptr == 10)
        return; // Memory leak

    delete ptr;
}
```

### With RAII

```cpp
void process()
{
    Sensor sensor(10);
    return; // Destructor releases the allocation.
}
```

Automatic objects are destroyed on normal scope exit, including early returns, and during exception stack unwinding. Fully constructed members are also destroyed if construction of their containing object fails. RAII does not guarantee cleanup on abnormal process termination.

| Resource | Acquire | Release | Typical RAII type |
|---|---|---|---|
| Dynamic memory | new | delete | std::unique_ptr, std::vector |
| File stream | Open | Close | std::ifstream, std::ofstream |
| POSIX file descriptor | open() | close() | Custom SafeFile |
| Socket descriptor | socket() | close() | Custom SafeSocket |
| Mutex ownership | lock() | unlock() | std::lock_guard |

## Interview Questions and Answers

**Q1. What is RAII?**  
A C++ technique that ties resource ownership to object lifetime and releases owned resources automatically through destruction.

**Q2. Is RAII limited to dynamic memory?**  
No. It also applies to file descriptors, streams, sockets, mutex locks and other resources.

**Q3. Does RAII work during exceptions?**  
Yes, fully constructed automatic objects are destroyed during stack unwinding.

**Q4. Do we have to close an ofstream manually?**  
No, its destructor closes the stream automatically. Explicit closing may be needed to detect or handle close errors.

[Back to index](README.md)
