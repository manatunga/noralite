# NORAlite

> Current Status: Phase 6 - Building NORAlite's custom RV32I Assembler | Language: Verilog, C++20, RV32I Asm | Licensed Under: MIT License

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

### Elaborated Hardware SoC Schematic
*Generated directly from NORAlite's structural Verilog RTL via AMD Vivado RTL Elaboration:*

<p align="center">
  <img src="assets/soc_schematic.svg" alt="NORAlite SoC RTL Schematic" width="100%">
</p>


## Hardware Specifications

| Subsystem | Specification |
| :--- | :--- |
| **ISA** | RISC-V RV32I (32-bit Base Integer Set — R, I, S, B, U, and J formats) |
| **Microarchitecture** | Single-cycle Harvard-style core (`CPI = 1.0`) |
| **Word & Address Width** | 32-bit datapath, 32-bit byte-addressed memory space |
| **Register File** | 32 × 32-bit registers (`x0`–`x31`, `x0` hardwired to `0`), 2 async read / 1 sync write |
| **ALU (`alu32`)** | Gate-level ripple-carry adder/subtractor, 5-stage barrel shifter, `SLT`/`SLTU`, bitwise logic |
| **Execution Units** | Dedicated `branch_unit`, 5-format `imm_gen`, and byte-aligning `lsu` (`wstrb[3:0]`) |
| **Instruction ROM (`imem`)** | 16 KB (`4,096` × 32-bit words) at `0x0000_0000`–`0x0000_3FFF` (`$readmemh` initialized) |
| **Data RAM (`dmem`)** | 16 KB (`4,096` × 32-bit words) at `0x0000_0000`–`0x0000_3FFF`, byte-masked writes (`SB`/`SH`/`SW`) |
| **MMIO Peripherals** | `0x1000_0000` UART TX Console · `0x1000_0004` Integer Debug · `0x1000_0008` System Halt |
| **Design Methodology** | Structural gate-level datapath (`and_gate`, `or_gate`, `xor_gate`, `not_gate`, `nand_gate`, `nor_gate` & `dff` primitives) + combinational control decoder |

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
- [x] Assemble the complete RV32I NORAlite computer system (SoC)

### Phase 6 - RV32I Custom Assembler (`src/assembler/`)

- [ ] Build the lexer and parser for RV32I assembly syntax (registers `x0`–`x31` / ABI names, labels, directives, and comments)
- [ ] Implement Pass 1: Symbol table resolution for branch/jump labels and `.data` offsets
- [ ] Implement Pass 2: Instruction encoder for all 37 RV32I instructions (R, I, S, B, U, and J formats) plus pseudo-instructions (`li`, `mv`, `nop`, `j`, `ret`)
- [ ] Emit Verilog-compatible `$readmemh` `.hex` machine-code binaries and verify with assembly test programs (`programs/`)

### Phase 7 - Minimal Runtime & Operating System (`src/os/`)

- [ ] Write startup boot code (`crt0.s`) to initialize the stack pointer (`sp`) and jump to `main`
- [ ] Implement core MMIO drivers in RV32I assembly/C (UART string/integer printing and clean system halt)
- [ ] Build basic memory management (`malloc`/`free` bump or free-list allocator) and string/math utility routines

### Phase 8 - High-Level Compiler & Full-Stack Integration (`src/compiler/`)

- [ ] Design the front-end lexer, parser, and Abstract Syntax Tree (AST) for a minimal systems language / C subset
- [ ] Implement semantic analysis, symbol scoping, and stack-frame variable allocation
- [ ] Build the RV32I code generator emitting `.s` assembly directly into the NORAlite assembler
- [ ] Automate end-to-end compilation and simulation (`source -> .s -> .hex -> noralite_soc`) via the root `Makefile`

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
