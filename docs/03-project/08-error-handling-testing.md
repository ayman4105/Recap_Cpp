# Error Handling & Testing — Phase 01

## 1. Null pointer guard

```cpp
void LogManager::addSink(ILogSink* sink) {
    if (sink == nullptr) {
        std::cerr << "Error: Invalid sink\n";
        return;
    }
    sinks.push_back(sink);
}
```

Early return prevents registration of nullptr. Calling write through nullptr is undefined behavior. This check does not guarantee that every non-null pointer is valid; object lifetimes must remain correct.

## 2. File errors

```cpp
if (!file.is_open()) {
    std::cerr << "Error: File is not open\n";
    return;
}
file << log << '\n';
if (file.fail()) {
    std::cerr << "Error: Failed to write log\n";
}
```

If opening the file fails in the constructor and we merely execute return;, the FileSinkImpl object still exists as long as no exception is thrown. write must prevent attempts to write when the file is not open. is_open alone does not detect write errors. Buffered writes may fail later during flush or close. The training version uses std::cerr, not exceptions, failover or a persistence guarantee.

## 3. Observed tests

| Case | Result |
|---|---|
| CMake configure, build & link | Passed |
| Console write | Passed |
| File write | Passed |
| Append on repeated runs | Passed |
| Three distinct messages (CPU/GPU/RAM) | Passed |
| Route to both registered sinks | Passed |
| Store messages in private buffer | Implemented, not checked independently |
| nullptr rejected | Guard implemented, actual run pending |
| Invalid path | Code reviewed, actual run pending |
| Write/flush failure | Not tested |
| Per-class unit tests | Not implemented |

## 4. Next manual tests (not yet run)

After confirming that error handling has been added to the code, use a temporary test in main or a test executable:

```cpp
manager.addSink(nullptr);
manager.log(log);
```

Expected: an invalid sink diagnostic; valid sinks receive the message without dereferencing null. Running this test without the guard may crash, so only run it after adding the check.

```cpp
FileSinkImpl invalid("missing-test-directory/test.txt");
manager.addSink(&invalid);
manager.log(log);
```

Choose a directory that truly does not exist, and ensure the invalid sink object remains alive while manager uses it. Expected: opening fails with a diagnostic; write skips the unopened file. The console continues working.

To verify append behavior without affecting the current log file, run the executable from a temporary directory:

```bash
exe="$(realpath build/telemetry)"
testdir="$(mktemp -d)"
(cd "$testdir" && "$exe" && "$exe" && wc -l text.txt && cat text.txt)
```

Expected six lines for the current three-message main, assuming a fresh log and successful file writes.

## 5. Remaining grading items

- Unit tests for each class; separate automated tests for multiple sinks and buffer content.
- CMake modules as libraries linked to main app.
- Bazel setup.
- PlantUML class/sequence diagrams.

These are part of the original project grading criteria, not verified parts of the current implementation. Always distinguish implemented, reviewed and tested.
