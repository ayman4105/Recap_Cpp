# Resource Management in the Telemetry Project

### Completed: Phase 1

- LogMessage stores its fields using std::string. The strings manage their own resources, so the class does not require custom copy, move or destructor implementations.
- FileSinkImpl owns an std::ofstream. The stream closes its file automatically when destroyed. Explicit close or flush may still be useful when checking I/O errors.
- LogManager stores messages by value in a vector and stores non-owning ILogSink pointers. Those sinks must remain alive while the manager uses them.
- The virtual destructor of ILogSink allows correct destruction through an owning base pointer when such ownership is used.

### Next: Phase 2

Apply resource management to telemetry input sources. A SafeFile or SafeSocket wrapper should manage a native descriptor with RAII and move-only ownership. A higher-level source can compose the RAII wrapper rather than managing the descriptor manually.

The smart pointer exercises and Phase 2 implementation are not yet completed.

## Interview Questions and Answers

**Q1. What is RAII?**  
A C++ technique that ties resource ownership to object lifetime and releases owned resources automatically through destruction.

**Q2. Do we have to close an ofstream manually?**  
No, its destructor closes the stream automatically. Explicit closing may be needed to detect or handle close errors.

**Q3. Why prefer the Rule of Zero?**  
Resource management is delegated to existing RAII types, reducing custom code and opportunities for ownership bugs.

**Q4. Which design rule applies to our exercise and LogMessage?**  
The manually owning Sensor exercise implements the Rule of Five. LogMessage uses resource-managing strings and follows the Rule of Zero approach.

[Back to index](README.md)
