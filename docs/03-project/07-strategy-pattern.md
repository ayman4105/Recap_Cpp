# Strategy Design Pattern & Open/Closed Principle

## Concept

A design pattern is a design approach to a recurring problem, not a ready-made library.

Strategy allows different implementations of the same function behind a common interface. Select the strategy without coupling the caller to a concrete implementation.

| Role | Telemetry project |
|---|---|
| Context | LogManager |
| Strategy interface | ILogSink |
| Concrete strategy | ConsoleSinkImpl |
| Concrete strategy | FileSinkImpl |
| Client | main.cpp |

```text
LogManager -- uses --> ILogSink
                         ^
                         |
             +-----------+-----------+
       ConsoleSinkImpl         FileSinkImpl
```

```cpp
manager.addSink(&console);
manager.addSink(&file);
manager.log(msg);
```

The project applies the Strategy concept and uses several strategies for the same message (fan-out), rather than selecting only one strategy. The manager calls the same write() function using dynamic dispatch.

## Strategy vs Open/Closed Principle

| Concept | Meaning |
|---|---|
| Strategy | Multiple implementations through a common interface |
| Open/Closed Principle | Open for extension and closed for modification in the part designed for extension |

To add SocketSinkImpl, create a concrete class derived from ILogSink, implement write(), and register its address with the manager. LogManager does not need modification in the current design; main or the configuration/build may need updating to register the new sink.

## Interview answer

We applied Strategy through ILogSink, an interface with a pure virtual write function. Each sink has its own implementation: ConsoleSinkImpl displays messages on the screen, and FileSinkImpl writes them to a file. LogManager uses ILogSink* and routes messages through runtime polymorphism. This lets us add new sinks without changing the core manager implementation, supporting the Open/Closed Principle.

## Practice

What is the difference between Strategy and OCP? One is a design pattern; the other is a design principle.
Did we pass a reference to addSink? No, we passed a pointer using &console. The write function itself takes const LogMessage&.
