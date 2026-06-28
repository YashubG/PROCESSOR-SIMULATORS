CC      := gcc
CFLAGS  := -Wall -O2
BIN     := bin

# Program to assemble + run with `make run` (override on the command line)
PROG    ?= examples/palindrome.asm
IMAGE   ?= memory.txt

.PHONY: all run clean

all: $(BIN)/assembler $(BIN)/processor

$(BIN)/assembler: src/assembler.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $<

$(BIN)/processor: src/processor.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $<

$(BIN):
	mkdir -p $(BIN)

# Assemble PROG into a binary memory image, then simulate it.
# The processor prints the per-cycle datapath trace and writes the final
# memory state back to $(IMAGE).
run: all
	$(BIN)/assembler $(PROG) $(IMAGE)
	$(BIN)/processor $(IMAGE)

clean:
	rm -rf $(BIN) $(IMAGE)
