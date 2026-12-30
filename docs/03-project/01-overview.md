# Telemetry Logging System — Overview

Telemetry means collecting system measurements (CPU/GPU/RAM). Logging turns measurements or events into messages that can be recorded and analyzed. A source supplies data; a sink receives output.

```text
Sources -> Formatter -> LogManager -> Buffer -> Sinks
                                            -> Console
                                            -> File
                                            -> Network (future)
```

This is a simplified view of the final goal, not a description of a fully implemented system.

## Five-day plan (target, not completed)

| Day | Phase | Required scope |
|---|---|---|
| 1 | Phase 01 | Core synchronous logging: LogMessage, ILogSink, Console/File sinks, LogManager with buffer and routing |
| 2 | Phase 02 | ITelemetrySource, SafeFile or SafeSocket, RAII, move/copy, rule of zero/five |
| 3 | Phase 03 | enum class, policy templates, optional, constexpr, formatter with thresholds |
| 4 | Phase 04 | RingBuffer required, concurrency, std::thread, mutex, condition_variable |
| 5 | Phase 05–06 | SOME/IP request-response source; configurable application facade; integration/review |

Phase 03 Factory/Builder and Phase 04 ThreadPool are bonuses; Phase 05 CommonAPI event mode is a mega bonus; Phase 06 JSON configuration is an optional advanced approach. Scope based on previously reviewed project README/phase descriptions. Exact later interfaces to be checked before implementation.

## Current state

Phase 01 synchronous core complete: LogMessage, ILogSink, ConsoleSinkImpl, FileSinkImpl, LogManager, operator<< bonus and CMake. Integration output confirmed on terminal and text.txt across repeated executions. Error checks were reviewed, but actual failure-path verification and independent buffer/unit tests remain pending.

Raw sources, automatic timestamps, threshold inference, threads, network and JSON are not implemented yet. Messages are manually prepared. The five-day plan is a target; progress depends on practice and debugging time. See [Phase 01](02-phase-01.md), [testing checklist](08-error-handling-testing.md) and [interview progress](04-interview-progress.md).
