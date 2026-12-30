# File Handling — ofstream & RAII introduction

## Concept

Just as std::cout writes to the screen, std::ofstream writes to a file. Both are output streams.

| Class | Responsibility |
|---|---|
| std::ifstream | Read |
| std::ofstream | Write |
| std::fstream | Read and write |

```cpp
#include <fstream>
int main() {
    std::ofstream file("file1.txt", std::ios::app);
    file << "hello ayman\n";
}
```

The ofstream destructor closes the file automatically at the end of its scope. Call close() explicitly if you need to control when closing occurs or check for errors.

## Append vs Truncate

| Mode | Behavior |
|---|---|
| std::ios::app | Every write appends to the file; preserves previous contents |
| std::ios::trunc | Discards contents when opening |
| std::ios::out | Writing; the usual default ofstream mode truncates when append is not requested |
| std::ios::in | Reading |
| std::ios::binary | Binary mode |

In the first exercise, running the program repeatedly after adding app produced a new line below the old contents each time. This is why FileSinkImpl uses append mode.

## FileSink lifecycle

```text
Constructor -> Open file (append)
write(log)  -> Write formatted LogMessage
Destructor  -> ofstream closes file
```

```cpp
FileSinkImpl::FileSinkImpl(const std::string& filename)
    : file(filename, std::ios::app)
{
}
```

The file variable is a member object of FileSinkImpl. The initializer list calls the appropriate constructor before the body executes.

Mistakes encountered: std::iso::app instead of std::ios::app, and ending the constructor definition with a semicolon instead of a body.

## Error checking

is_open() checks whether the file is open; fail() checks whether failbit or badbit is set. They are not equivalent. Buffered output errors may become visible during flush or close. See [Error Handling](08-error-handling-testing.md).

## Interview summary

We used ofstream inside FileSinkImpl and opened the file in append mode in the constructor. Each write(log) uses the shared operator<<. The file member closes the file automatically at the end of FileSinkImpl's lifetime, which is a practical example of RAII. Resource management will be covered in more detail in Phase 02.
