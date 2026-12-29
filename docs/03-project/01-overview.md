# Telemetry Logging System — Overview

Telemetry = جمع قياسات النظام (CPU/GPU/RAM). Logging = تحويل القياسات أو الأحداث إلى رسائل قابلة للتسجيل والتحليل. Source يمد النظام بالبيانات؛ Sink يستقبل المخرجات.

```text
Sources -> Formatter -> LogManager -> Buffer -> Sinks
                                            -> Console
                                            -> File
                                            -> Network (future)
```

دي صورة مبسطة للهدف النهائي وليست وصفًا لما تم تنفيذه بالكامل.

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

Phase 01 is synchronous only. Raw sources, real timestamps, threshold inference, threads, network, JSON are not implemented yet. We use manually prepared messages. 5-day plan is a target; progress depends on practice and debugging time.
