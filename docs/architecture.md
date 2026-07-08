# Architecture and class diagram

This project uses a lightweight pipeline in which the public logger API creates log records, hands them to a background handler, and dispatches them to one or more sinks.

## Class diagram

```mermaid
classDiagram
    class Logger {
        -Level level_
        -std::mutex mutex_
        +Logger(level)
        +add_sink(sink)
        +set_level(level)
        +log(level, format_str, args)
        +trace(...)
        +debug(...)
        +info(...)
        +warn(...)
        +error(...)
        +critical(...)
    }

    class Log_Handler {
        -BoundedBlockingQueue log_queue_
        -std::vector<std::shared_ptr<Sink>> sinks_
        -std::mutex sinks_mutex_
        -std::thread worker_thread_
        -bool stopped_
        +instance()
        +add_sink(sink)
        +process_log(record)
        +stop()
    }

    class Sink {
        <<abstract>>
        +log(record)
    }

    class ConsoleSink {
        -std::mutex console_mutex_
        +log(record)
    }

    class FileSink {
        -std::ofstream file_stream_
        -std::mutex file_mutex_
        +FileSink(filename)
        +log(record)
    }

    class LogRecord {
        +Level level
        +std::string message
        +std::string timestamp
        +std::thread::id thread_id
    }

    class Level {
        <<enum>>
        trace
        debug
        info
        warn
        error
        critical
        off
    }

    class log_formatter {
        <<abstract>>
        +format(record)
    }

    class TextFormatter {
        +format(record)
    }

    class JSONFormatter {
        +format(record)
    }

    class BoundedBlockingQueue {
        +push(record)
        +pop()
    }

    Logger --> Log_Handler : uses
    Logger --> LogRecord : creates
    Log_Handler --> BoundedBlockingQueue : queues records
    Log_Handler --> Sink : dispatches to
    Log_Handler --> LogRecord : consumes
    Sink <|-- ConsoleSink
    Sink <|-- FileSink
    log_formatter <|-- TextFormatter
    log_formatter <|-- JSONFormatter
    Sink ..> LogRecord : receives
    log_formatter ..> LogRecord : formats
```

## Notes

- The public API is centered around Logger.
- Log_Handler runs asynchronously and decouples logging from the caller thread.
- Sink implementations provide output targets such as console or file.
- Formatter classes can be used to transform records into text or JSON output.
