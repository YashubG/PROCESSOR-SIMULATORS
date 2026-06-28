# Processor Simulators — IAS & Single-Cycle MIPS

Two CPUs built from the instruction set up, in two languages, for two very
different eras of computer architecture:

- **`ias-processor/`** — a simulator of the **IAS machine** (the 1948 Princeton
  von Neumann computer), written in **C**, together with a custom **assembler**
  that compiles an extended IAS assembly language into binary machine code.
- **`mips-single-cycle/`** — a simulator of a **single-cycle 32-bit MIPS**
  (RISC) processor, written in **Python**, that executes assembled MIPS binaries
  through a full fetch → decode → execute → memory → write-back datapath.

Each simulator models real hardware components (registers, ALU, control unit,
memory) as explicit software structures and operates on binary words rather than
native integers, so the programs trace the actual movement of data through the
machine instead of just computing the final answer.

---

## At a glance

| | IAS machine | Single-cycle MIPS |
|---|---|---|
| **Language** | C | Python |
| **Era / style** | 1948, von Neumann | 1980s, RISC |
| **Word size** | 40-bit | 32-bit |
| **Instruction packing** | 2 × 20-bit instructions per word | 1 instruction per word |
| **Toolchain** | Custom assembler (in this repo) | MARS / pre-assembled binaries |
| **Registers modelled** | AC, MQ, MBR, IBR, IR, PC, MAR | 32 GPRs + HI/LO |
| **Pipeline** | Fetch / decode / execute (left & right) | Fetch / decode / execute / mem / write-back |
| **Demo programs** | Palindrome check | Palindrome, Fibonacci, Binary exponentiation |

---

## Repository layout

```
processor-simulators/
├── ias-processor/          # IAS machine simulator + assembler (C)
│   ├── src/                #   assembler.c, processor.c
│   ├── examples/           #   sample IAS assembly programs
│   └── Makefile
├── mips-single-cycle/      # Single-cycle MIPS simulator (Python)
│   ├── src/processor.py
│   ├── programs/           #   human-readable MIPS .asm sources
│   └── memory/             #   assembled instruction + data memory images
└── docs/                   # Original design reports (PDF)
```

---

## Quick start

**IAS machine** (needs `gcc` / `make`):

```bash
cd ias-processor
make run PROG=examples/palindrome.asm
# assembles the program to a binary memory image, runs the simulator,
# and writes the final memory state back to memory.txt
```

**Single-cycle MIPS** (needs Python 3, no dependencies):

```bash
cd mips-single-cycle
python3 src/processor.py palindrome     # or: fibonacci | power
# prints the final register file; writes data memory to memory/output/
```

Each sub-project has its own README with the ISA details, datapath walkthrough,
and how to add your own programs.

---

## What's implemented

**IAS machine**
- A two-pass-free assembler that translates IAS assembly into 40-bit binary
  words, packing two 20-bit instructions per word, with comment handling and
  overflow / invalid-address error checking.
- The base IAS ISA plus four custom instructions added to make richer programs
  possible: `COMP` (compare), `JUMPP` (conditional jump on positive AC),
  `HALT`, and `NOP`.
- A processor that drives the full instruction cycle in binary — incrementing
  the program counter, shuttling words through MAR/MBR/IBR/IR, and performing
  add/subtract/multiply/divide/compare in the accumulator and MQ register.

**Single-cycle MIPS**
- 17 R-, I-, and J-type instructions: `add`, `addi`, `sub`, `mult`, `div`,
  `mfhi`, `mflo`, `and`, `andi`, `slt`, `beq`, `bne`, `j`, `lw`, `sw`, `srl`.
- Opcode/funct decoding split between a main control unit and an ALU control
  unit, with sign extension, branch resolution in the execute stage, and HI/LO
  registers for multiply and divide results.
- Three demo programs verified end-to-end:
  palindrome check (`12321 → 1`), Fibonacci (`fib(10) → 55`), and binary
  exponentiation (`3^4 → 81`).

---

## Acknowledgements

Originally developed as coursework for **EG 212 — Computer Architecture:
Processor Design** at the International Institute of Information Technology,
Bangalore (IIIT-B), 2024. The full design write-ups for both assignments are in
[`docs/`](docs/).

> If this was a team project, list your collaborators here so credit is clear.

## License

Released under the MIT License — see [LICENSE](LICENSE).
