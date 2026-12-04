# DynaScope architecture notes

## The two phases to keep separate

A DynamoRIO client has two distinct jobs:

1. **Instrumentation time:** DynamoRIO asks the client to inspect a decoded basic block while creating code-cache code. The client inserts clean calls before selected application instructions.
2. **Application execution time:** the inserted clean calls run when the application reaches those instrumented instructions. They update counters or emit records.

A basic-block callback is not itself proof that the application executed the block. The block may be translated and never reached. That is why counters are updated by inserted instrumentation, not simply by incrementing inside the translation callback.

## Why the first version uses clean calls

A clean call is a call from instrumented application code into a C/C++ client function. It is easy to reason about and is ideal for learning. It also adds substantial overhead when inserted before every instruction. The first DynaScope clients intentionally favor clarity over speed.

The next performance step is to replace hot-path clean calls with inline instrumentation, per-thread counters, and buffered output. DynamoRIO's `drreg`, `drutil`, and `drx` extensions are useful as the project grows.

## Why counters use a mutex

The sample workload is multithreaded. A single shared counter increment is not automatically safe across application threads. This version serializes updates with a DynamoRIO mutex so the beginner implementation has clear correctness semantics. Per-thread counters and aggregation at process exit are a better scalable design.

## Address interpretation

The trace clients emit process virtual addresses at runtime. Linux ASLR can relocate modules between runs. A future module tracker should record module load bases and convert each address to a stable `(module, offset)` pair. Absolute addresses alone are not suitable for comparing separate runs.
