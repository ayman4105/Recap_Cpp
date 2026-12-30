# Phase 01 — Core Synchronous Logging

## Requirements

1. LogMessage: app name, context, time, severity, text.
2. ILogSink: pure virtual write and defaulted virtual destructor.
3. ConsoleSinkImpl, FileSinkImpl implement ILogSink.
4. LogManager stores messages in private buffer and routes to all registered sinks.
5. Bonus: operator<< to format messages.

## Current file layout (based on shared terminal output and snippets)
```text
Recap_Cpp/
├── README.md
├── docs/
└── project/
    ├── CMakeLists.txt
    ├── include/
    │   ├── LogMessage.hpp
    │   ├── LogManager.hpp
    │   └── sinks/
    │       ├── ILogSink.hpp
    │       ├── ConsoleSinkImpl.hpp
    │       └── FileSinkImpl.hpp
    ├── src/
    │   ├── LogMessage.cpp
    │   ├── LogManager.cpp
    │   └── sinks/
    │       ├── ConsoleSinkImpl.cpp
    │       └── FileSinkImpl.cpp
    ├── main.cpp
    ├── build/       # Generated, ignored
    └── text.txt    # Runtime log output
```

## Architecture

```text
                         main()
                  LogMessage objects
                             |
                             v
                        LogManager
              +--------------+------------+
              v                           v
 vector<LogMessage> buffer    vector<ILogSink*> sinks
                                          |
                                  virtual write(msg)
                                 /                  \
                      ConsoleSinkImpl            FileSinkImpl
                             |                        |
                          Terminal                 text.txt
```

**Synchronous**: log() stores and then routes the message on the same calling thread; it returns after calling write for each sink. There are no threads or queue consumers in this phase. File stream buffering does not guarantee immediate persistence to disk.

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

Why class? The learner chose private fields and a friend operator. Do not add unused getters (YAGNI). Formatting belongs in the operator, not in spaces embedded in raw strings. Copy/move refactoring is deferred to Phase 02.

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

## FileSinkImpl — reviewed design

```cpp
// include/sinks/FileSinkImpl.hpp
#pragma once
#include <fstream>
#include <string>
#include "ILogSink.hpp"
class FileSinkImpl : public ILogSink {
private:
    std::ofstream file;
public:
    FileSinkImpl(const std::string& filename);
    void write(const LogMessage& log) override;
    ~FileSinkImpl() override = default;
};
```

```cpp
// src/sinks/FileSinkImpl.cpp
#include "sinks/FileSinkImpl.hpp"
#include <iostream>
FileSinkImpl::FileSinkImpl(const std::string& filename)
    : file(filename, std::ios::app) {
    if (!file.is_open())
        std::cerr << "Error: Cannot open file: " << filename << '\n';
}
void FileSinkImpl::write(const LogMessage& log) {
    if (!file.is_open()) {
        std::cerr << "Error: File is not open\n";
        return;
    }
    file << log << '\n';
    if (file.fail())
        std::cerr << "Error: Failed to write log\n";
}
```

The basic version was tested successfully; the code above includes the reviewed error handling that has not yet been verified on failure paths. std::ofstream owns the file and closes it automatically upon destruction (RAII). See [File Handling](05-file-handling.md).

## LogManager — reviewed implementation

```cpp
// include/LogManager.hpp
#pragma once
#include <vector>
#include "LogMessage.hpp"
#include "sinks/ILogSink.hpp"
class LogManager {
private:
    std::vector<ILogSink*> sinks;
    std::vector<LogMessage> buffer;
public:
    void addSink(ILogSink* sink);
    void log(const LogMessage& msg);
};
```

```cpp
// src/LogManager.cpp
#include "LogManager.hpp"
#include <iostream>
void LogManager::addSink(ILogSink* sink) {
    if (sink == nullptr) {
        std::cerr << "Error: Invalid sink\n";
        return;
    }
    sinks.push_back(sink);
}
void LogManager::log(const LogMessage& msg) {
    buffer.push_back(msg);
    for (auto* sink : sinks) {
        sink->write(msg);
    }
}
```

The null guard has been written; a diagnostic message was added during review. The original auto& loop is correct; auto* was chosen for the documented version because it copies the address without changing vector elements.

- buffer stores a copy of every message; no pop or deletion occurs after routing.
- sinks stores non-owning pointers; the manager does not own or delete the sinks.
- The caller must ensure that sinks remain alive throughout their use. A nullptr check does not detect dangling pointers.
- The manager does not know the concrete sink type; virtual dispatch invokes the correct write implementation.
- The buffer grows without a bound in the current version. Phase 04 will introduce RingBuffer; it is not implemented here.

## Integration test — main.cpp

```cpp
#include "LogMessage.hpp"
#include "LogManager.hpp"
#include "sinks/ConsoleSinkImpl.hpp"
#include "sinks/FileSinkImpl.hpp"

int main() {
    LogMessage log("TelemetryApp", "18:30:45", "CPU", "WARNING",
                   "CPU usage is 85%");
    LogMessage log1("TelemetryApp", "18:30:46", "GPU", "CRITICAL",
                    "GPU usage is 99%");
    LogMessage log2("TelemetryApp", "18:30:47", "RAM", "INFO",
                    "RAM usage is 50%");
    ConsoleSinkImpl console;
    FileSinkImpl file("text.txt");
    LogManager manager;
    manager.addSink(&console);
    manager.addSink(&file);
    manager.log(log);
    manager.log(log1);
    manager.log(log2);
}
```

Actual console output shared by Ayman:

```text
[TelemetryApp] [18:30:45] [CPU] [WARNING] CPU usage is 85%
[TelemetryApp] [18:30:46] [GPU] [CRITICAL] GPU usage is 99%
[TelemetryApp] [18:30:47] [RAM] [INFO] RAM usage is 50%
```

text.txt showed the same three messages appended on each run. Build and routing verified; buffer contents not independently verified. See [Error Handling & Testing](08-error-handling-testing.md).

## Final Interview Summary

In Phase 01, we developed a synchronous logging system. We started with LogMessage to represent the application name, timestamp, context, severity and text. We overloaded operator<< using friend and ostream& to provide consistent formatting for console and file output.

Next, we created an abstract interface called ILogSink, with a pure virtual write function and a virtual destructor. Two derived classes implement it: ConsoleSinkImpl displays messages on the terminal, while FileSinkImpl records them in a file using append mode and relies on ofstream for file management.

Instead of calling each sink individually from main, we created LogManager. It has two vectors: one stores copies of messages and the other stores addresses of registered sinks. When log(msg) is called, it pushes the message into the buffer, iterates over all sinks and calls write using runtime polymorphism. Messages are not popped in Phase 01.

The design applies the Strategy pattern: the manager depends on an interface rather than a specific implementation. New sinks can be added without modifying the manager, supporting the Open/Closed Principle. We also used CMake to organize the build and linking process.

## Scope still pending

Failure-path testing, independent buffer/unit tests and module libraries/Bazel/PlantUML documentation items remain. Phase 02 not started. The snippets above are normalized reviewed versions, not a direct inspection or replacement of the source files on the user's workstation.
