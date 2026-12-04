# DynaScope

**DynaScope** is a beginner-friendly collection of dynamic binary analysis clients for **Linux x86-64**, written in **C and C++**, using [DynamoRIO](https://dynamorio.org/).

The goal is to learn how a running native program behaves: which instructions execute, how control flow moves, how memory operands are used, and which system calls occur.

> Learning edition: the first clients deliberately use DynamoRIO clean calls for clarity. This is much slower than production instrumentation. Do not use the trace clients on large workloads without adding limits or buffering.

## Implemented clients

| Client | Language | Output | What it measures |
|---|---|---|---|
| `inscount` | C | `inscount.csv` | Dynamic application-instruction executions |
| `opcode_frequency` | C++ | `opcode_frequency.csv` | Dynamic counts grouped by DynamoRIO opcode |
| `bbcount` | C | `bbcount.csv` | Dynamic basic-block entries |
| `branch_count` | C | `branch_count.csv` | Executed conditional branch instructions |
| `call_trace` | C | `calls.log` | Call-site PCs, one per executed call (direct and indirect) |
| `call_edges` | C | `call_edges.csv` | Static source/target PCs for executed direct calls; indirect targets are not included |
| `memory_operand_count` | C | `memory_operands.csv` | Executed memory source and destination operands |
| `syscall_trace` | C | `syscalls.csv` | Thread ID and Linux syscall number before each syscall |
| `instrace` | C | `instructions.csv` | Per-instruction PC and opcode trace |
| `bbtrace` | C | `basic_blocks.log` | Basic-block start PC per execution |

All addresses are runtime absolute addresses. Address Space Layout Randomization (ASLR) means they can change between runs. These initial tools include application instructions seen by the basic-block instrumentation callback; they do not attempt to symbolize addresses into function names.

### Important interpretation notes

- `inscount` counts executed application instructions, not instructions present in the file's static disassembly. REP/string instruction iteration semantics and special emulation cases require more careful treatment in a production counter.
- `opcode_frequency` uses DynamoRIO's internal opcode IDs and names; opcode IDs are specific to DynamoRIO's decoder version.
- `branch_count` counts conditional branch instruction executions. It does **not** yet distinguish taken from not-taken outcomes.
- `call_trace` records call-site addresses, not resolved callee names or indirect-call destinations. `call_edges` records direct call targets available at decode time; indirect calls are intentionally omitted.
- `memory_operand_count` counts memory source and destination operands. It does not record effective addresses, bytes transferred, cache misses, or REP iterations.
- `syscall_trace` records syscall numbers, not decoded names or arguments.
- Trace clients can generate very large files and add substantial runtime overhead.
- Counts are protected by a global mutex for correctness and simplicity. This is intentionally not a high-performance design.

## Repository layout

```text
dynascope/
├── CMakeLists.txt
├── common/client_common.h
├── clients/
│   ├── instruction_count/       # C
│   ├── opcode_frequency/        # C++
│   ├── basic_block_count/       # C
│   ├── branch_count/            # C
│   ├── call_trace/              # C
│   ├── call_edges/              # C
│   ├── memory_operand_count/    # C
│   ├── syscall_trace/           # C
│   ├── instruction_trace/       # C
│   └── basic_block_trace/       # C
├── tests/workload.c
├── scripts/build.sh
└── scripts/run.sh
```

## 1. Install prerequisites

You need:

- Linux x86-64
- CMake 3.16+
- GCC or Clang with C11 and C++17 support
- pthread development headers
- A Linux x86-64 DynamoRIO release package

Download a suitable release from the [DynamoRIO releases page](https://github.com/DynamoRIO/dynamorio/releases). Extract it somewhere, for example `$HOME/opt/DynamoRIO-Linux`.

Set the install path:

```bash
export DYNAMORIO_HOME="$HOME/opt/DynamoRIO-Linux"
```

If the package's CMake config is not in `$DYNAMORIO_HOME/cmake`, set `DYNAMORIO_CMAKE_DIR` to the directory containing `DynamoRIOConfig.cmake`.

## 2. Build DynaScope

```bash
./scripts/build.sh
```

The build script configures CMake with the DynamoRIO package and builds all ten client shared libraries.

## 3. Build the sample workload

```bash
mkdir -p build/tests
gcc -O0 -g -pthread tests/workload.c -o build/tests/workload
```

## 4. Run a client

Run commands from the repository root because output files are written to the current working directory.

```bash
./scripts/run.sh inscount ./build/tests/workload
./scripts/run.sh opcode_frequency ./build/tests/workload
./scripts/run.sh bbcount ./build/tests/workload
./scripts/run.sh branch_count ./build/tests/workload
./scripts/run.sh call_trace ./build/tests/workload
./scripts/run.sh call_edges ./build/tests/workload
./scripts/run.sh memory_operand_count ./build/tests/workload
./scripts/run.sh syscall_trace ./build/tests/workload
```

The trace clients can be run similarly, but their output may be large:

```bash
./scripts/run.sh instrace ./build/tests/workload
./scripts/run.sh bbtrace ./build/tests/workload
```

Inspect the generated CSV/log files in the repository root.

## 5. How a client works

Most clients follow the same lifecycle:

1. `dr_client_main` initializes DynamoRIO extensions and registers callbacks.
2. DynamoRIO calls the basic-block instrumentation callback when it creates code-cache fragments.
3. The callback examines application instructions and inserts a clean call before the instruction of interest.
4. The clean call updates a counter or writes a trace record when the application instruction executes.
5. The exit callback writes final results, closes files, and unregisters callbacks.

The key distinction is that instrumentation happens when DynamoRIO builds code-cache fragments, while inserted clean calls run when the instrumented application code executes.

## Learning path

1. Read `clients/instruction_count/client.c` and identify initialization, instrumentation, clean-call, and exit callbacks.
2. Compare it with `clients/basic_block_count/client.c` to see how a basic block is recognized.
3. Study `clients/opcode_frequency/client.cpp` to see the C++ client variant.
4. Compare source and destination operands in `memory_operand_count`.
5. Run `instrace` on a tiny program and correlate a few PCs with `objdump -d` output (remember ASLR).
6. Extend `branch_count` to record taken/not-taken outcomes using DynamoRIO's conditional-branch instrumentation API.

## Practice exercises

Start with the counting clients, then move through the tracing clients. Suggested exercises:

1. Add a command-line option to limit trace output to a fixed number of records.
2. Change `bbcount` or `inscount` to maintain one counter per application thread and aggregate at process exit.
3. Extend `branch_count` to record whether each conditional branch was taken or not taken.
4. Resolve direct and indirect call targets in `call_trace`, or convert absolute PCs to module-relative offsets.
5. Replace clean-call counters with inline instrumentation and compare runtime overhead.
6. Add a small test script that rebuilds the project and validates one counting client and one trace client.

These exercises are intentionally incremental. Keep the original behavior working as you experiment, and use the architecture notes to distinguish instrumentation-time work from execution-time work.

## Next milestones

- Per-thread counters and buffered trace output (remove global hot-path mutexes).
- Module-relative addresses and module load/unload tracking.
- Branch taken/not-taken and edge coverage.
- Effective memory-address tracing using `drutil`/`drreg`.
- Direct/indirect call target resolution and call graph construction.
- Function-level profiling with symbol support (`drsyms`).
- Heap allocation tracking through function wrapping.
- Executable-memory and runtime code-generation monitoring.
- JSON output, command-line options, filters, and regression tests.

## License

MIT for DynaScope-authored code. DynamoRIO is a separate project with its own license; this repository does not redistribute it.
