# DynaScope

DynaScope is a small practice project for learning how to write [DynamoRIO](https://dynamorio.org/) clients on Linux x86-64.

The clients observe a running program and report things such as instruction counts, basic blocks, branches, calls, memory operations, and system calls. The code is meant to be read and changed as you learn.

## What is included

- Instruction and basic-block counters
- Branch, call, memory, opcode, and system-call counters
- Instruction and basic-block trace clients
- A small C workload for testing
- Simple CMake build and run scripts

## Requirements

- Linux x86-64
- CMake 3.16 or newer
- GCC or Clang
- A Linux x86-64 DynamoRIO release

Download DynamoRIO from the [official releases page](https://github.com/DynamoRIO/dynamorio/releases). Extract it to:

```bash
$HOME/opt/DynamoRIO-Linux
```

If DynamoRIO is already extracted elsewhere, set:

```bash
export DYNAMORIO_HOME=/path/to/DynamoRIO-Linux
```

## Build

From the repository root:

```bash
./scripts/build.sh
```

Build the sample workload:

```bash
mkdir -p build/tests
gcc -O0 -g -pthread tests/workload.c -o build/tests/workload
```

## Run a client

Run this from the repository root:

```bash
./scripts/run.sh inscount ./build/tests/workload
```

Other available clients:

```bash
./scripts/run.sh opcode_frequency ./build/tests/workload
./scripts/run.sh bbcount ./build/tests/workload
./scripts/run.sh branch_count ./build/tests/workload
./scripts/run.sh call_trace ./build/tests/workload
./scripts/run.sh call_edges ./build/tests/workload
./scripts/run.sh memory_operand_count ./build/tests/workload
./scripts/run.sh syscall_trace ./build/tests/workload
./scripts/run.sh instrace ./build/tests/workload
./scripts/run.sh bbtrace ./build/tests/workload
```

Each client creates an output file in the repository root. Trace clients can produce large files, so use a small workload with them.

## Learning notes

Start by reading the instruction-count client:

- `clients/instruction_count/client.c`

Then compare it with:

- `clients/basic_block_count/client.c` for basic-block behavior
- `clients/opcode_frequency/client.cpp` for the C++ example
- `clients/memory_operand_count/client.c` for operand handling
- `clients/instruction_trace/client.c` for writing a trace

The basic flow is:

1. DynamoRIO starts the client.
2. The client registers a basic-block callback.
3. DynamoRIO examines the program's instructions.
4. The client adds instrumentation or clean calls.
5. The program exits and the client writes its output.

For more detail, see [docs/architecture.md](docs/architecture.md).

## Practice ideas

- Change `bbcount` to report a minimum or maximum count.
- Add a limit to `instrace` or `bbtrace`.
- Try changing `branch_count` to include branch addresses or target addresses in the output.
- Add thread-specific counters to `inscount`.
- Convert runtime addresses in a trace into module-relative addresses.
- Replace a clean call with faster inline instrumentation.

## License

MIT. DynamoRIO is licensed separately and is not included in this repository.
