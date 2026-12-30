# Vector, Range-based for & auto

## Vector basics

std::vector is a dynamic contiguous container that can append elements with push_back(). size() is the current number of elements; capacity() is the storage available before reallocation.

```cpp
std::vector<int> numbers{10, 20, 30};
numbers.push_back(40);
```

## Range-based for

```cpp
for (auto num : numbers) {
    std::cout << num << '\n';
}
```

The variable num is a copy of the element; no index is required.

| Syntax | Meaning |
|---|---|
| auto x | Value copy (for these element types) |
| auto& x | Reference to original element |
| const auto& x | Read-only access through reference |
| auto* x | Copy of a pointer element |

```cpp
std::vector<int> numbers{1,2,3};
for (auto x : numbers) {
    x = 100;
}
for (auto& x : numbers) {
    x += 10;
}
for (auto x : numbers) {
    std::cout << x << '\n';
}
```

Output: 11, 12, 13. The first loop modifies a copy whose lifetime ends after each iteration (it is not necessarily stored on the stack because of optimization). The second loop modifies the original elements.

## Application in LogManager

```cpp
std::vector<ILogSink*> sinks;
sinks.push_back(&console);
sinks.push_back(&file);
sinks.push_back(&console);

for (auto* sink : sinks) {
    sink->write(msg);
}
```

size() = 3. The message appears twice on the screen and once in the file, assuming valid objects. We did not create three objects; we stored three addresses. Registering the same address twice writes the message twice in the current design.

```text
sinks[0] --+
           +-> Console object
sinks[2] --+
sinks[1] ----> File object
```

auto* sink is ILogSink*. auto& sink is ILogSink*& (a reference to a pointer); both work in the loop. We chose auto* because we do not change the addresses stored in the vector. Copying a pointer does not copy the object.

## Why not vector<ILogSink>?

ILogSink is an abstract class, so actual objects of that type cannot be instantiated as elements. A pointer or reference to the base supports concrete derived objects without object slicing.

## Lifetime

Non-owning pointers: the manager does not own the sinks. The caller must preserve their lifetimes. Creating console and file before manager in main ensures manager is destroyed before them when the scope ends. Do not use a pointer to an object whose lifetime has ended. Vector reallocation relocates the pointer elements, not the objects they point to.

vector<LogMessage> buffer stores copies of messages rather than addresses. There is no pop in Phase 01.
