# Class Diagrams: Increments 1-5

One UML class diagram for each increment of the LogFlow pipeline. Each diagram shows the
code at that increment's tag (`v1` ... `v5`). Classes that did not change are shown in a
shorter form in the later diagrams.

The project is written in C++17. `Source`, `Stage` and `Sink` are abstract classes with
pure virtual functions; the diagrams show them as interfaces.

The submitted document (Turkish) is [UML_Diyagramlari_2304040472.pdf](UML_Diyagramlari_2304040472.pdf).

## Notation

| Symbol | Meaning |
|--------|---------|
| «interface», italic name | abstract class; italic operations are pure virtual |
| «struct», «utility», «typedef», «enumeration» | plain data, free functions, type alias, enum |
| dashed line, hollow triangle | realization (a class implements an interface); `<string, LogRecord>` are the template arguments |
| solid line, hollow triangle | generalization (inheritance) |
| filled diamond | composition: the part belongs to its owner |
| solid arrow | association, with its multiplicity (1, 0..*) |
| dashed arrow | dependency: «use», «create», «throws» |
| `+` / `-` | public / private |

## 1. The Skeleton Pipeline (`v1`)

`Source`, `Stage` and `Sink` interfaces and the `Pipeline` that connects them. Lines are
read from a file (`FileLineSource`) and printed (`ConsoleSink`). Components emit through
an `Emitter` instead of returning a value, so a stage can produce zero, one or many
outputs. `ErasedEmitter` connects the typed `Emitter<T>` to the pipeline's type-erased chain.

![Increment 1](v1.svg)

## 2. Typed Records and the First Real Filter (`v2`)

`ParserStage` turns text lines into `LogRecord` objects; malformed lines are counted and
skipped. `LogRecord` is immutable and built with `LogRecord::Builder`; its `attributes`
map is the extension point for later data.

![Increment 2](v2.svg)

## 3. Composition: Filtering, Projection and the Pipeline Builder (`v3`)

`PredicateFilterStage` keeps records that match a `Predicate`, `ProjectionStage` keeps only
the chosen fields (`ProjectedRecord`) and `FileSink` writes to a file. `PipelineBuilder`
checks at compile time that connected components fit together. Command-line `Options`
are turned into a pipeline by `PipelineAssembly`.

![Increment 3](v3.svg)

## 4. Configuration-Driven Composition and the Stage Registry (`v4`)

The pipeline is described in a YAML file. `PipelineLoader` reads it, looks up every type
name in the `StageRegistry` and creates the components with the registered factories
(`StageFactory`). `Params` validates the parameters; configuration errors are reported with
`ConfigError` before any data is read. A new stage type needs one entry in
`BuiltinComponents`.

![Increment 4](v4.svg)

## 5. Error Handling, Validation and the Dead-Letter Channel (`v5`)

Each stage has an `ErrorPolicy` (FAIL_FAST, SKIP, DEAD_LETTER, RETRY(n)). Failed records go
to a second sink, the dead-letter sink, as `FailedRecord`. `StageException` concerns one
record and is recoverable; `PipelineException` stops the run. `ValidationStage` checks the
`ValidationRule`s from the configuration, and `RunSummary` holds the counts of each run.

![Increment 5](v5.svg)
