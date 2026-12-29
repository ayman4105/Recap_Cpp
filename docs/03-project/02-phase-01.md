# Phase 01 — Core Synchronous Logging

## Requirements

1. LogMessage: app name, context, time, severity, text.
2. ILogSink: pure virtual write and defaulted virtual destructor.
3. ConsoleSinkImpl, FileSinkImpl implement ILogSink.
4. LogManager stores messages in private buffer and routes to all registered sinks.
5. Bonus: operator<< to format messages.

## Current file layout (from local terminal and screenshot)
```text
Recap_Cpp/
├── README.md
├── docs/
└── project/
    ├── CMakeLists.txt
    ├── include/
    │   ├── LogMessage.hpp
    │   └── sinks/
    │       ├── ILogSink.hpp
    │       └── ConsoleSinkImpl.hpp
    ├── src/
    │   ├── LogMessage.cpp
    │   └── sinks/
    │       └── ConsoleSinkImpl.cpp
    └── main.cpp
```
CMakeLists.txt exists in user's repo; its contents have not been verified.

## LogMessage — reviewed version

```cpp
// include/LogMessage.hpp
#pragma once
#include <string>
#include <ostream>

class LogMessage {
private:
    std::string appName;
    std::string timestamp;
    std::string context;
    std::string severity;
    std::string text;
public:
    LogMessage(std::string appName, std::string timestamp,
               std::string context, std::string severity, std::string text)
        : appName(appName), timestamp(timestamp), context(context),
          severity(severity), text(text) {}
    friend std::ostream& operator<<(std::ostream& os, const LogMessage& log);
};
```

```cpp
// src/LogMessage.cpp
#include "LogMessage.hpp"
std::ostream& operator<<(std::ostream& os, const LogMessage& log) {
    os << "[" << log.appName << "] ";
    os << "[" << log.timestamp << "] ";
    os << "[" << log.context << "] ";
    os << "[" << log.severity << "] ";
    os << log.text;
    return os;
}
```

Why class? اختيار المستخدم؛ private fields وfriend operator. لا نضيف Getters غير مستخدمة (YAGNI). التنسيق داخل operator، مش مسافات مزروعة في raw strings. Copy/move refactoring deferred to Phase 02.

## ILogSink — reviewed

```cpp
// include/sinks/ILogSink.hpp
#pragma once
#include "LogMessage.hpp"
class ILogSink {
public:
    virtual void write(const LogMessage& log) = 0;
    virtual ~ILogSink() = default;
};
```

## ConsoleSinkImpl — reviewed

```cpp
// include/sinks/ConsoleSinkImpl.hpp
#pragma once
#include "ILogSink.hpp"
class ConsoleSinkImpl : public ILogSink {
public:
    void write(const LogMessage& log) override;
};
```

```cpp
// src/sinks/ConsoleSinkImpl.cpp
#include "sinks/ConsoleSinkImpl.hpp"
#include <iostream>
void ConsoleSinkImpl::write(const LogMessage& log) {
    std::cout << log << '\n';
}
```

## Test example

```cpp
// main.cpp
#include "LogMessage.hpp"
#include "sinks/ConsoleSinkImpl.hpp"
int main() {
    LogMessage log("TelemetryApp", "18:30:45", "CPU",
                   "WARNING", "CPU usage is 85%");
    ConsoleSinkImpl console;
    console.write(log);
}
```

Expected:
```text
[TelemetryApp] [18:30:45] [CPU] [WARNING] CPU usage is 85%
```

The user's actual successful console run was seen; snippets here capture reviewed design with clean include paths, trimming extra spaces and suggested newline. These notes do not modify project source.

## Next coding tasks (not yet implemented)

- FileSinkImpl: implement write into a file via std::ofstream; decide file opening/append and error handling.
- LogManager: private message buffer and registered sinks; route to each sink using abstract interface; ownership/lifetime strategy must be explicit.
- Tests: console/file outputs, multiple sinks, invalid file path, routing and buffer behavior.
- CMake: create build configuration; original project grading mentions module libraries and tests, which are not done yet.
