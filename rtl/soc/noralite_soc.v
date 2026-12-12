// File: rtl/soc/noralite_soc.v
// Description: Top-level module for the NORAlite SoC in Verilog. This module integrates 
//              the CPU, memory, and peripherals into a single system-on-chip design. It
//              takes in 1-bit clock and reset signals, and provides interfaces for external
//              communication and control. In return, it outputs the 1-bit halt signal.
module noralite_soc #( parameter INIT_FILE = "") (
    input wire clk,
    input wire rst,
    output wire halt
);
    wire [31:0] inst;
    wire [31:0] dmem_rdata;
    wire [31:0] imem_addr;
    wire [31:0] dmem_addr;
    wire [31:0] dmem_wdata;
    wire [3:0] dmem_wstrb;

    cpu32 noralite_cpu (
        .clk(clk),
        .rst(rst),
        .inst(inst),
        .dmem_rdata(dmem_rdata),
        .imem_addr(imem_addr),
        .dmem_addr(dmem_addr),
        .dmem_wdata(dmem_wdata),
        .dmem_wstrb(dmem_wstrb)
    );

    imem #(.INIT_FILE(INIT_FILE)) noralite_imem (
        .addr(imem_addr),
        .inst(inst)
    );

    wire [31:0] ram_rdata;
    wire [31:0] mmio_rdata;
    wire ram_we;
    wire mmio_we;

    addr_decoder noralite_addr_decoder (
        .addr(dmem_addr),
        .wstrb(dmem_wstrb),
        .ram_rdata(ram_rdata),
        .mmio_rdata(mmio_rdata),
        .ram_we(ram_we),
        .mmio_we(mmio_we),
        .cpu_rdata(dmem_rdata)
    );

    dmem noralite_dmem (
        .clk(clk),
        .we(ram_we),
        .addr(dmem_addr),
        .wdata(dmem_wdata),
        .wstrb(dmem_wstrb),
        .rdata(ram_rdata)
    );

    mmio noralite_mmio (
        .clk(clk),
        .rst(rst),
        .we(mmio_we),
        .addr(dmem_addr),
        .wdata(dmem_wdata),
        .rdata(mmio_rdata),
        .halt(halt)
    );
endmodule