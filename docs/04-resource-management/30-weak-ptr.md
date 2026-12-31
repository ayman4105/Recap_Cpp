# std::weak_ptr — Non-owning Observation

A weak_ptr observes an object managed by shared_ptr without extending its lifetime. It does not increase the strong count. Unlike a borrowed raw pointer, it can detect expiration and attempt to acquire temporary shared ownership safely.

## Practical exercise

```cpp
#include <iostream>
#include <memory>

int main()
{
    auto p = std::make_shared<int>(100);
    std::weak_ptr<int> observer = p;

    std::cout << p.use_count() << '\n';       // 1
    std::cout << observer.expired() << '\n';  // 0

    auto tmp = observer.lock();
    if (tmp)
        std::cout << *tmp << '\n';           // 100

    std::cout << p.use_count() << '\n';       // 2

    p.reset();
    std::cout << observer.expired() << '\n';  // 0

    tmp.reset();
    std::cout << observer.expired() << '\n';  // 1

    auto again = observer.lock();
    std::cout << static_cast<bool>(again) << '\n'; // 0
}
```

The final reset of tmp was the missing step in the student's exercise.

## Lifetime tracking

| Step | Strong owners | Strong count | expired() |
|---|---|---:|---|
| Create p | p | 1 | — |
| Create observer | p | 1 | false |
| lock() succeeds | p, tmp | 2 | false |
| p.reset() | tmp | 1 | false |
| tmp.reset() | None | 0 | true |

## Member functions

- expired(): indicates whether the strong count is zero.
- lock(): returns a shared_ptr sharing ownership if still alive; otherwise, returns an empty shared_ptr.
- use_count(): returns the strong count of the associated ownership group.
- reset(): detaches the observer.

There is no direct dereference operator on weak_ptr. Prefer locking and testing the returned shared_ptr, rather than assuming that a prior expired() check guarantees continued lifetime.

## Interview questions

**Q1. Is weak_ptr an owner?**  
No. It observes shared ownership without adding a strong reference.

**Q2. Does lock() increase the strong count?**  
Yes, if it succeeds and the returned shared_ptr is retained.

**Q3. Does resetting the original shared_ptr always make weak_ptr expire?**  
No. Other shared owners, including a handle returned by lock(), may still exist.

**Q4. What happens if you call lock() after expiration?**  
It returns an empty shared_ptr; the call itself is not an error.

**Q5. Why prefer weak_ptr over a raw pointer for observing a shared-owned object when lifetime may change?**  
It can detect expiration and acquire temporary shared ownership rather than dereferencing a potentially dangling address.

## Practice evaluation

Implementation: 9/10. Interview: 6/10. Revisit the lifetime of the shared_ptr returned by lock() and the empty return value after expiration.

[Resource management index](README.md)
