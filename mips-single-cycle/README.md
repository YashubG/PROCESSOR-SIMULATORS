# Single-Cycle MIPS Processor Simulator (Python)

A software model of a **single-cycle 32-bit MIPS** processor. Each instruction
completes in one pass through the classic datapath, with the major hardware
blocks — register file, ALU, main control, ALU control, and memory — written as
explicit Python structures operating on 32-bit binary strings.

## Datapath

Every instruction flows through five stages, implemented as methods on a
`Main_Control` class:

1. **Fetch** — read the instruction at `PC` from instruction memory; `PC += 4`.
2. **Decode** — split the opcode/funct fields, read source registers, and have
   the **ALU control** unit translate the control unit's `ALUOp` into a concrete
   ALU operation.
3. **Execute** — the `ALU` class performs the operation; branches (`beq`/`bne`)
   are resolved here and the jump target is computed.
4. **Memory access** — `lw` reads and `sw` writes data memory.
5. **Write-back** — the result is written to the destination register (or to the
   `HI`/`LO` pair for `mult`/`div`).

## Instruction set

| Type | Instructions |
|---|---|
| R-type | `add`, `sub`, `mult`, `div`, `mfhi`, `mflo`, `and`, `slt`, `srl` |
| I-type | `addi`, `andi`, `lw`, `sw`, `beq`, `bne` |
| J-type | `j` |

## Run

No dependencies — just Python 3:

```bash
python3 src/processor.py palindrome    # is 12321 a palindrome?  -> 1
python3 src/processor.py fibonacci     # fib(10)                 -> 55
python3 src/processor.py power          # 3 ^ 4                   -> 81
```

The simulator prints the final **register file** and writes the final **data
memory** to `memory/output/` (both binary and hex). Input memory images are
never modified.

Running with no argument uses the default images in
`memory/InstructionMemory.txt` and `memory/DataMemory.txt` (currently the
palindrome program).

## How a program is loaded

Each program has two memory images:

- **Instruction memory** (`memory/imem/<program>.txt`) — one 32-bit binary
  instruction per line, produced from the `.asm` source.
- **Data memory** (`memory/dmem/<program>.txt`) — the initial data, with the
  program's input placed at the address held in `$s7`.

The human-readable assembly for each program lives in `programs/`.

## Assembling your own program

The instruction-memory images here were produced with the **MARS** MIPS
assembler/simulator. To add a program:

1. Write your MIPS assembly (see `programs/` for examples).
2. Assemble it in MARS and dump the text segment as binary, one instruction per
   line, into `memory/imem/<name>.txt`.
3. Create `memory/dmem/<name>.txt` with your input words (32-bit binary,
   two's-complement) at the offsets your program reads from `$s7`.
4. Run `python3 src/processor.py <name>`.

> MARS is a third-party tool (Missouri State University) and is **not** bundled
> in this repo. Download it from the
> [MARS project page](https://dpetersanderson.github.io/) if you want to
> assemble new programs.

## Demo programs

| Program | Description | Example |
|---|---|---|
| `palindrome` | Reverses a number's digits and compares | `12321 → 1` (palindrome) |
| `fibonacci` | Iterative Fibonacci of the input | `fib(10) → 55` |
| `power` | Binary exponentiation in Θ(log n) | `3^4 → 81` |

## Files

```
mips-single-cycle/
├── src/processor.py        # the simulator
├── programs/               # human-readable MIPS assembly sources
│   ├── palindrome.asm
│   ├── fibonacci.asm
│   └── power.asm
└── memory/
    ├── imem/               # assembled instruction memory (one program each)
    ├── dmem/               # initial data memory (program inputs)
    ├── InstructionMemory.txt   # default run (= palindrome)
    └── DataMemory.txt
```
