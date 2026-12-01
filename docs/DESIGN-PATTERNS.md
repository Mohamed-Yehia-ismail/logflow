# Design Patterns in the LogFlow Pipeline (Increments 1-5)

The design patterns used in the pipeline program of increments 1-5 (`v1` ... `v5`), where
each one is used and why. The code excerpts come from the project (`...` marks omitted lines).

The submitted document (Turkish) is [Odev7_Tasarim_Kaliplari_2304040472.pdf](Odev7_Tasarim_Kaliplari_2304040472.pdf).

## Summary

| # | Pattern | Kind | Classes | Version |
|--:|---------|------|---------|---------|
| 1 | Pipes and Filters | architectural style | `Source`, `Stage`, `Sink`, `Pipeline` | v1 |
| 2 | Adapter | structural | `Pipeline::ErasedEmitter<T>` | v1 |
| 3 | Template Method (hook methods) | behavioral | `Pipeline::run`, `open()` / `close()` | v1, v3 |
| 4 | Builder | creational | `LogRecord::Builder`, `PipelineBuilder` | v2, v3 |
| 5 | Immutable Value Object | value object | `LogRecord`, `ProjectedRecord`, `FailedRecord` | v2, v3, v5 |
| 6 | Strategy | behavioral | `Predicate`, `ErrorPolicy`, `ValidationRule` | v3, v5 |
| 7 | Dependency Injection | dependency management | `Pipeline`, `ConsoleSink`, `PipelineLoader` | v1, v4 |
| 8 | Factory | creational | `StageFactory`, `BuiltinComponents` | v4 |
| 9 | Registry | lookup table | `StageRegistry` | v4 |
| 10 | Fail Fast | error handling | `PipelineLoader`, `ConfigError`, `FAIL_FAST` | v4, v5 |
| 11 | Dead Letter Channel | enterprise integration pattern | `Pipeline`, `FailedRecord`, dead-letter sink | v5 |
| 12 | Test Double | testing | `CollectingEmitter` | v1 |

## 1. Pipes and Filters

**Where:** `core/Source.hpp`, `core/Stage.hpp`, `core/Sink.hpp`, `core/Pipeline.hpp`, since v1.

**How:** the whole program follows this style. A `Source` produces data (`FileLineSource`
reads lines), `Stage`s are the filters (`ParserStage`, `PredicateFilterStage`,
`ProjectionStage`, `ValidationStage`) and a `Sink` writes the result (`ConsoleSink`,
`FileSink`). `Pipeline` connects them in order; each filter passes its output to the next
through an `Emitter` (the pipe). Filters do not know each other, only their input and
output types.

**Why:** each stage is written and tested alone, stages can be reordered, and a new stage
does not affect the others. The ordering experiment of increment 3 relies on this.

```cpp
template <typename I, typename O>
class Stage {
public:
    virtual void process(const I& input, Emitter<O>& out) = 0;
    virtual void open() {}
    virtual void close() {}
};
```

The chain inside `Pipeline` (each link processes the item and passes it on) looks like
Chain of Responsibility, but there one object handles the request; here every stage
handles every item. So it is not counted as a separate pattern.

## 2. Adapter

**Where:** `Pipeline::ErasedEmitter<T>` in `core/Pipeline.hpp`, v1.

**How:** stages expect a typed `Emitter<T>` (`ParserStage` takes an `Emitter<LogRecord>`).
The pipeline carries items as `std::any` through a chain of `std::function`s (`Next`),
because stages produce different types. `ErasedEmitter` implements `Emitter<T>` and turns
`emit()` into a call of `Next`. Target: `Emitter<T>`; adaptee: `Next`; adapter:
`ErasedEmitter<T>`; client: the stages.

**Why:** stage code stays typed and simple; type erasure stays inside `Pipeline`.

```cpp
template <typename T>
class ErasedEmitter : public Emitter<T> {
public:
    explicit ErasedEmitter(const Next& next) : next_(next) {}
    void emit(const T& item) override { next_(std::any(item)); }
private:
    const Next& next_;
};
```

## 3. Template Method (hook methods)

**Where:** `Pipeline::run()` in `src/core/Pipeline.cpp`; `Stage::open()` / `close()` since
v1, `Sink::open()` / `close()` since v3.

**How:** `run()` executes the steps of a run in a fixed order: open the sink, open the
stages in order, let the data flow, close the stages in reverse order, close the sink.
Everything that was opened is closed even when the run fails. Components only override
the `open()` / `close()` hooks; `FileSink` opens its file in `open()` and flushes its
buffer in `close()`.

**Why:** the order of acquiring and releasing resources is written once, correctly.

```cpp
sink_.open();
for (; opened < stages_.size(); ++opened) stages_[opened].open();
produce_(first);
while (opened > 0) stages_[--opened].close();
...
sink_.close();
```

In the classic pattern the algorithm and the hooks are in one class hierarchy. Here the
algorithm is in `Pipeline` and the hooks are in the components; the idea is the same.

## 4. Builder

**Where:** `LogRecord::Builder` (`model/LogRecord.hpp`, v2) and `PipelineBuilder`
(`core/PipelineBuilder.hpp`, v3).

**How:** `LogRecord` is immutable and has nine fields. Instead of a long constructor, the
builder collects the fields one by one and `build()` creates the record in one step;
`ParserStage` builds every record this way. `PipelineBuilder` is a fluent interface:
each step knows the current item type (`Step<T>`), `via()` adds a stage and `to()` adds the
sink. A stage whose input type does not fit is a compile error (`static_assert`).

**Why:** readable construction, and wrong connections are caught at compile time.

```cpp
LogRecord::Builder builder;
builder.timestamp(*timestamp)
    .clientIp(m[1].str())
    .method(parts[0])
    .path(parts[1])
    .status(statusCode)
    .bytes(byteCount)
    .raw(line);
return builder.build();

Pipeline p = PipelineBuilder::from(std::make_unique<FileLineSource>(in))
                 .via(std::make_unique<ParserStage>())
                 .via(std::make_unique<PredicateFilterStage<>>(predicates::minStatus(400)))
                 .to(std::make_unique<FileSink<LogRecord>>(out));
```

## 5. Immutable Value Object

**Where:** `LogRecord` (v2), `ProjectedRecord` (v3), `FailedRecord` (v5).

**How:** `LogRecord` has only `const` accessors and a private constructor, so only the
builder creates one. "Changing" a record means creating a new one: `withAttribute()`
returns a modified copy.

**Why:** a record passes through many stages; no stage can corrupt what another sees.

```cpp
class LogRecord : public Record {
public:
    int status() const { return status_; }
    const std::string& path() const { return path_; }
    LogRecord withAttribute(const std::string& key, const std::string& value) const;
private:
    LogRecord() = default;
    ...
};
```

## 6. Strategy

**Where:** `Predicate` in `PredicateFilterStage` (v3), `ErrorPolicy` (v5), `ValidationRule` (v5).

**How:** the filter stage does not know its condition; the condition is a function object
passed in (`std::function<bool(const T&)>`). `minStatus`, `pathPrefix`, `timeBetween` and
`compare` (v4) produce different strategies. The error policy of each stage is chosen in
the configuration (FAIL_FAST, SKIP, DEAD_LETTER, RETRY(n)) and the pipeline behaves
accordingly; here the strategies are selected with an `enum`, but the behavior still
changes per stage at run time. Each validation rule is a check function, and
`ValidationStage` runs all of them without knowing which they are.

**Why:** a new condition, rule or policy does not change the stage's code.

```cpp
void process(const T& item, Emitter<T>& out) override {
    if (predicate_(item)) out.emit(item);
}

inline Predicate minStatus(int minimum) {
    return [minimum](const LogRecord& r) { return r.status() >= minimum; };
}
```

## 7. Dependency Injection

**Where:** `Pipeline` and `ConsoleSink` (v1), `PipelineLoader` (v4).

**How:** `Pipeline` does not create its components; it receives them as `unique_ptr`s.
`ConsoleSink` receives the stream it writes to (`std::cout` in the program, an
`std::ostringstream` in tests). `PipelineLoader` receives its `StageRegistry`, so a test
can pass a registry with its own stage type.

**Why:** loose coupling and easy testing.

```cpp
explicit ConsoleSink(std::ostream& out = std::cout) : out_(out) {}

Pipeline pipeline(std::make_unique<FileLineSource>(path));
pipeline.addStage(std::make_unique<ParserStage>())
        .setSink(std::make_unique<ConsoleSink<>>());
```

## 8. Factory

**Where:** `StageFactory<S>` (`config/StageRegistry.hpp`) and the factory functions in
`src/config/BuiltinComponents.cpp`, v4.

**How:** the loader does not know the concrete classes. Each component type has a factory
function that validates its `Params` and creates the object; the loader only calls it.

**Why:** creation and parameter checks are in one place; the loader is not affected by
new component types.

```cpp
template <typename S>
using StageFactory = std::function<std::unique_ptr<S>(const Params&)>;

std::unique_ptr<ProjectionStage> projectStage(const Params& p) {
    p.allowOnly({"fields"});
    const std::vector<std::string> fields = p.requireList("fields");
    ...
    return std::make_unique<ProjectionStage>(fields);
}
```

The GoF Factory Method uses subclasses; here the factory is a function object, the usual
C++ form of the same idea.

## 9. Registry

**Where:** `StageRegistry` (`config/StageRegistry.hpp`), v4.

**How:** a table from the name in the YAML file (`filter`) to the component's factory.
Registration is data, not a `switch`: a new stage type is one line in
`BuiltinComponents.cpp`, and the loader does not change. The table also records each
component's input and output type, so the loader checks that the pipeline fits together
before reading any data.

**Why:** open for new components, closed for modification of existing code.

```cpp
registry.addSource<FileLineSource>("file", fileSource);
registry.addStage<ParserStage>("parse", parseStage);
registry.addStage<PredicateFilterStage<>>("filter", filterStage);
registry.addStage<ProjectionStage>("project", projectStage);
registry.addStage<ValidationStage>("validate", validateStage);
```

`builtinRegistry()` returns a new table on every call. A Singleton was deliberately not
used, so tests cannot affect each other.

## 10. Fail Fast

**Where:** `PipelineLoader`, `Params`, `ConfigError` (v4); the FAIL_FAST policy (v5).

**How:** configuration errors (unknown stage, missing parameter, wrong type, impossible
order) are found before a single line of data is read, and reported with the file, the
line and a suggested fix. In v5, a stage running under FAIL_FAST stops the run at the
first bad record and names the stage and the record.

**Why:** an error shows up as early as possible and close to its cause.

```
$ ./logflow --config tests/fixtures/configs/unknown-stage.yaml
logflow: configuration error: tests/fixtures/configs/unknown-stage.yaml:8:
stage 2 (filtr): unknown stage type 'filtr'. Known stage types: filter,
parse, project, validate. Did you mean 'filter'?
```

## 11. Dead Letter Channel

**Where:** `Pipeline::process()`, `FailedRecord`, the dead-letter sink, v5.

**How:** a record that cannot be processed is not lost: it goes as
`FailedRecord(rawInput, stageName, exception, timestamp)` to a second sink, apart from the
main line. From here on the pipeline is no longer a straight line. With the corrupted
test file, 3 valid records reach the main output, 7 bad ones reach the dead-letter file,
and the summary counts balance.

**Why:** bad data does not stop the run, and no record disappears silently.

```cpp
case ErrorPolicy::Kind::DeadLetter:
case ErrorPolicy::Kind::Retry:
    ++stats.deadLettered;
    deadLetter_.consume(std::any(FailedRecord{stage.raw(item), stage.options.name, e.what(),
                                              std::chrono::system_clock::now(),
                                              summary_.recordsRead}));
    return;
```

## 12. Test Double

**Where:** `tests/support/CollectingEmitter.hpp`; classes such as `ListSource` and
`ListSink` in the tests.

**How:** a stage test uses a fake `Emitter` that stores everything emitted into it, instead
of a real file or console. The test feeds the stage an input and checks the vector.

**Why:** a stage is tested alone, without files or a pipeline, quickly and exactly.

```cpp
template <typename T>
class CollectingEmitter : public Emitter<T> {
public:
    void emit(const T& item) override { items.push_back(item); }
    std::vector<T> items;
};
```

## Conclusion

The base of the project is the Pipes and Filters style. The other patterns solve specific
problems inside it: building records and pipelines (Builder, Factory, Registry), choosing
behavior from outside (Strategy), connecting types (Adapter), opening and closing
resources in the right order (Template Method) and handling errors (Fail Fast, Dead Letter
Channel). The patterns were not chosen in advance; each came from a need in one of the
increments.
