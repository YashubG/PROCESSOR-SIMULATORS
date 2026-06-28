# IAS Machine — Assembler & Processor Simulator (C)

A software model of the **IAS machine**, the von Neumann computer built at the
Institute for Advanced Study, Princeton (1948) — one of the first stored-program
binary computers. This sub-project contains two tools:

1. **`assembler.c`** — compiles IAS assembly into a binary memory image.
2. **`processor.c`** — loads that memory image and simulates the machine,
   executing instructions in binary and writing the final memory state back out.

## The IAS at a glance

- **40-bit words**, each holding either one number or **two 20-bit
  instructions** (a *left* and a *right* instruction).
- Each instruction is an **8-bit opcode** + a **12-bit address** (addresses
  `0`–`4095`).
- Core registers: `AC` (accumulator), `MQ` (multiplier-quotient), `MBR`
  (memory buffer), `IBR` (instruction buffer), `IR` (instruction register),
  `PC` (program counter), `MAR` (memory address register).

The simulator implements each of these as an array and moves data between them
exactly as the hardware would, so a run prints the sequence of register
transfers (PC → MAR → MBR → …) as it executes.

## Build

```bash
make            # builds bin/assembler and bin/processor
```

## Run

The simplest path is the combined `run` target, which assembles a program into
a memory image and then executes it:

```bash
make run PROG=examples/palindrome.asm
```

Or use the two tools separately:

```bash
bin/assembler examples/palindrome.asm memory.txt   # assembly -> binary image
bin/processor memory.txt                           # simulate; rewrites memory.txt
```

`processor` prints the micro-operations of each instruction cycle to the
terminal and writes the **final memory state** back to the image file. Inspect
it with `grep -v '^$' memory.txt` to see the non-empty words.

## Instruction set

Standard IAS instructions are supported (load variants, `STOR`, `JUMP` /
`JUMP+` left and right, `ADD`, `SUB`, `MUL`, `DIV`, `LSH`, `RSH`, …). Four
instructions were **added on top of the original ISA** to support richer
programs:

| Mnemonic | Opcode | Meaning |
|---|---|---|
| `NOP`  | `00000000` | No operation / filler word |
| `HALT` | `11111111` | Marks the end of an instruction block |
| `COMP M(X)` | `00010110` | Compare `AC` with `M(X)`; write 0 if equal, else ±1 |
| `JUMPP M(X,0:19)` | `11000000` | Jump to left instruction only if `AC > 0` |
| `JUMPP M(X,20:39)` | `11100000` | Jump to right instruction only if `AC > 0` |

The assembler also ignores anything after the instruction on a line, so
assembly programs can be commented freely.

## Example: palindrome check (`examples/palindrome.asm`)

Reads a decimal number from memory, reverses its digits by repeatedly dividing
by 10 (using `JUMPP` to loop while the running value is positive), then uses the
custom `COMP` instruction to compare the reversed number with the original. The
result word is `0` for a palindrome, otherwise ±1.

## Writing your own program

Write IAS assembly (one instruction or data word per line) and assemble it:

```bash
bin/assembler my_program.asm memory.txt
bin/processor memory.txt
```

Data words are written as signed decimals on their own line; the assembler
encodes them as 40-bit sign-magnitude values and pads instruction words with
`NOP` where needed to keep two-per-word alignment.

## Files

```
ias-processor/
├── src/
│   ├── assembler.c    # IAS assembly -> 40-bit binary memory image
│   └── processor.c    # IAS machine simulator
├── examples/
│   ├── palindrome.asm           # digit-reversal palindrome check
│   └── instruction-set-test.asm # exercises every supported instruction
└── Makefile
```
