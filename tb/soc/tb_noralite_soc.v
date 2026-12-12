module tb_noralite_soc;

    reg  clk;
    reg  rst;
    wire halt;

    integer cycles;

    noralite_soc uut (
        .clk(clk),
        .rst(rst),
        .halt(halt)
    );

    initial clk = 1'b0;
    always #5 clk = ~clk;

    initial begin
        // Load RV32I program directly into SoC Instruction ROM
        // x10 = 0x1000_0000 (MMIO base address)
        uut.noralite_imem.mem[0]  = 32'h1000_0537; // lui  x10, 0x10000

        // Print "NORAlite!\n" via SB to 0(x10) [0x1000_0000]
        uut.noralite_imem.mem[1]  = 32'h04E0_0093; // addi x1, x0, 'N' (78)
        uut.noralite_imem.mem[2]  = 32'h0015_0023; // sb   x1, 0(x10)
        uut.noralite_imem.mem[3]  = 32'h04F0_0093; // addi x1, x0, 'O' (79)
        uut.noralite_imem.mem[4]  = 32'h0015_0023; // sb   x1, 0(x10)
        uut.noralite_imem.mem[5]  = 32'h0520_0093; // addi x1, x0, 'R' (82)
        uut.noralite_imem.mem[6]  = 32'h0015_0023; // sb   x1, 0(x10)
        uut.noralite_imem.mem[7]  = 32'h0410_0093; // addi x1, x0, 'A' (65)
        uut.noralite_imem.mem[8]  = 32'h0015_0023; // sb   x1, 0(x10)
        uut.noralite_imem.mem[9]  = 32'h06C0_0093; // addi x1, x0, 'l' (108)
        uut.noralite_imem.mem[10] = 32'h0015_0023; // sb   x1, 0(x10)
        uut.noralite_imem.mem[11] = 32'h0690_0093; // addi x1, x0, 'i' (105)
        uut.noralite_imem.mem[12] = 32'h0015_0023; // sb   x1, 0(x10)
        uut.noralite_imem.mem[13] = 32'h0740_0093; // addi x1, x0, 't' (116)
        uut.noralite_imem.mem[14] = 32'h0015_0023; // sb   x1, 0(x10)
        uut.noralite_imem.mem[15] = 32'h0650_0093; // addi x1, x0, 'e' (101)
        uut.noralite_imem.mem[16] = 32'h0015_0023; // sb   x1, 0(x10)
        uut.noralite_imem.mem[17] = 32'h0210_0093; // addi x1, x0, '!' (33)
        uut.noralite_imem.mem[18] = 32'h0015_0023; // sb   x1, 0(x10)
        uut.noralite_imem.mem[19] = 32'h00A0_0093; // addi x1, x0, '\n' (10)
        uut.noralite_imem.mem[20] = 32'h0015_0023; // sb   x1, 0(x10)

        // Compute 10 + 25 = 35, store to RAM[0], reload, and print via 4(x10) [0x1000_0004]
        uut.noralite_imem.mem[21] = 32'h00A0_0093; // addi x1, x0, 10
        uut.noralite_imem.mem[22] = 32'h0190_0113; // addi x2, x0, 25
        uut.noralite_imem.mem[23] = 32'h0020_81B3; // add  x3, x1, x2  (x3 = 35)
        uut.noralite_imem.mem[24] = 32'h0030_2023; // sw   x3, 0(x0)   (RAM[0] = 35)
        uut.noralite_imem.mem[25] = 32'h0000_2203; // lw   x4, 0(x0)   (x4 = 35)
        uut.noralite_imem.mem[26] = 32'h0045_2223; // sw   x4, 4(x10)  (MMIO INT print 35)

        // Trigger program halt via SW to 8(x10) [0x1000_0008]
        uut.noralite_imem.mem[27] = 32'h0010_0093; // addi x1, x0, 1
        uut.noralite_imem.mem[28] = 32'h0015_2423; // sw   x1, 8(x10)

        // Hold reset for 1 cycle
        rst = 1'b1;
        @(posedge clk);
        #1;
        rst = 1'b0;

        // Clock the SoC until halt goes high (timeout after 100 cycles)
        cycles = 0;
        while (!halt && cycles < 100) begin
            @(posedge clk);
            #1;
            cycles = cycles + 1;
        end

        if (!halt) begin
            $display("FAIL [noralite_soc]: Timed out after %0d cycles without halting!", cycles);
            $finish(1);
        end

        if (uut.noralite_dmem.mem[0] !== 32'd35) begin
            $display("FAIL [noralite_soc]: Expected RAM[0]=35, got %0d", uut.noralite_dmem.mem[0]);
            $finish(1);
        end

        $display("PASS: NORAlite SoC executed program, printed via MMIO, and halted in %0d cycles!", cycles);
        $finish(0);
    end
endmodule