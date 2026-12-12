# NORAlite

> Current Status: Phase 5 - Hardware SoC Layer | Language: Verilog, C/C++ | Licensed Under: MIT License

**NORAlite\*** is a 32-bit (RV32I) computer system based on the RISC-V architecture, engineered from scratch in synthesizable Verilog — spanning primitive logic gates up to a custom assembler, operating system, and compiler.

Built with a strict bottom-up philosophy, the project eliminates high-level black-box abstractions to reconstruct every layer of a general-purpose computing stack:

- Hardware RTL: Primitive logic gates, 32-bit ALU, sequential registers, RAM, ROM, and a full 32-bit CPU.
- Software Toolchain: A custom assembler and a compiler targeting either a subset of C or a custom language (under consideration).

_\*Fun fact: NORA stands for "No One Reads Assembly"._

## Architecture

NORAlite implements a minimalistic, general-purpose full-stack computer system based on the 32-bit RISC-V integer base set (RV32I).

At the core of its hardware, NORAlite houses a Harvard-style single-cycle processor integrating core components (ALU, program counter, 32 general-purpose registers, branch unit, control unit, and LSU). Strip away all abstraction, and the hardware of NORAlite is an amalgamation of self-created primitive logic gates (`AND`, `OR`, `NOT`, and `NAND`).

Alongside the RISC-V CPU, NORAlite also contains dedicated external RAM and ROM modules wired into the CPU at a top-level SoC module. This paves the way for much more convenient testing and allows for modular peripheral upgrades in the future.

Below is the planned architecture at a glance as a stack:

```
+--------------------------------------------------------+
|                   SOFTWARE TOOLCHAIN                   |
|                                                        |
|   [ Custom Language / C ]  --->  [ Custom Assembler ]  |
|                                          |             |
|                                  ( RV32I Machine Code) |
+------------------------------------------|-------------+
                                           v
+--------------------------------------------------------+
|                   HARDWARE SOC LAYER                   |
|                                                        |
|   [ Instruction ROM ] ---> instr[31:0]                 |
|           ^                     |                      |
|     imem_addr[31:0]             v                      |
|           |           +-------------------+            |
|           +-----------|     RV32I CPU     |            |
|                       |      (cpu32)      |            |
|           +---------->|                   |---+        |
|           |           +-------------------+   |        |
|   dmem_rdata[31:0]                      dmem_addr/     |
|           |                             wdata/wstrb    |
|   [ Address Decoder ] <-----------------------+        | 
|      |           |                                     | 
|      v           v                                     |
| [ Data RAM ]  [ MMIO ]                                 |
+--------------------------------------------------------+

```

## Quick Start

### Prerequisites

- **Icarus Verilog** (`iverilog` and `vvp`)
- **GNU Make** (`make`)

### Build & Run Simulations

```bash
# Clone the repository
git clone https://github.com/manatunga/noralite
cd noralite

# Compile all RTL modules and testbenches
make

# Run the full RV32I CPU integration testbench
vvp build/tb_cpu32.vvp

# Or run every unit and integration testbench in build/
make test
```

## Current Status

### Phase 1 - Logic Gates Foundation

- [x] Create Verilog modules for primitive logic gates (And, Or, Not, Nand, Nor, Xor, Mux, and DMux)
- [x] Construct Verilog modules for 32-bit buses (And32, Or32, Not32, Xor32, and Mux32)
- [x] Build Verilog modules for multi-way variants (Or32Way, Nor32Way, Mux4Way, Mux8Way, Mux4Way32, Mux8Way32, DMux4Way, and DMux8Way)

### Phase 2 - Arithmetic Logic Unit

- [x] Build 32-bit arithmetic circuits for ALU32 (HalfAdder, FullAdder, Add32, Inc32, BarrelShift32)
- [x] Construct the 32-bit Arithmetic Logic Unit (ALU32)

### Phase 3 - Sequential Logic, Registers and Counter

- [x] Create the Data Flip-Flop, 1-bit, and 32-bit loadable registers
- [x] Build the 32 general-purpose 32-bit registers (Register File)
- [x] Construct the Program Counter (PC)

### Phase 4 - Central Processing Unit

- [x] Build the Immediate Generator module (Sign Extension Unit)
- [x] Construct the Branch Comparator Unit module
- [x] Create the Load-Store Unit (LSU)
- [x] Implement the Instruction Decoder and Control Unit
- [x] Assemble NORAlite's RV32I Central Processing Unit (CPU)

### Phase 5 - Hardware SoC Layer

- [x] Construct the instruction Read-Only Memory (ROM)
- [x] Build the data Random Access Memory (RAM)
- [x] Create the memory address decoder
- [x] Add memory-mapped I/O (MMIO)
- [ ] Assemble the NORAlite SoC

## Repository Structure

```
noralite/
├── rtl/                  # Synthesizable Verilog hardware
│   ├── gates/            # Primitive & multi-bit logic gates
│   ├── alu/              # Adders, barrel shifter, and 32-bit ALU
│   ├── memory/           # DFF, registers, register file, and Program Counter
│   ├── core/             # CPU datapath, decoder, LSU, and branch unit
│   └── soc/              # ROM, RAM, address decoder, MMIO, and top-level SoC
├── tb/                   # Verilog testbenches mirroring rtl/
│   ├── gates/
│   ├── alu/
│   ├── memory/
│   ├── core/
│   └── soc/
├── src/                  # Software toolchain & OS
├── programs/             # Assembly tests & software applications
├── Makefile              # End-to-end build & simulation pipeline
└── README.md             # Full-stack architecture & roadmap
```

## License

© 2026 | Licensed under the [MIT License](LICENSE).
