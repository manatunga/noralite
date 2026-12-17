module tb_noralite_soc;

    reg  clk;
    reg  rst;
    wire halt;

    integer cycles;
    reg [1023:0] hex_file;
    reg [1023:0] dmem_file;

    noralite_soc uut (
        .clk(clk),
        .rst(rst),
        .halt(halt)
    );

    initial clk = 1'b0;
    always #5 clk = ~clk;

    initial begin
        // Load RV32I program from +HEX=<path> plusarg, or default to smoke test
        if (!$value$plusargs("HEX=%s", hex_file)) begin
            hex_file = "build/soc_smoke_test.hex";
        end

        $display("Loading instruction ROM from: %0s", hex_file);
        $readmemh(hex_file, uut.noralite_imem.mem);

        if ($value$plusargs("DMEM=%s", dmem_file)) begin
            $readmemh(dmem_file, uut.noralite_dmem.mem);
        end


        // Sanity check that the file loaded and first instruction isn't X
        if (uut.noralite_imem.mem[0] === 32'hxxxx_xxxx) begin
            $display("FAIL [noralite_soc]: Failed to load %0s (mem[0] is X)", hex_file);
            $finish(1);
        end

        // Hold reset for 1 cycle
        rst = 1'b1;
        @(posedge clk);
        #1;
        rst = 1'b0;

        // Clock the SoC until halt goes high (timeout after 1000 cycles)
        cycles = 0;
        while (!halt && cycles < 5000) begin
            @(posedge clk);
            #1;
            cycles = cycles + 1;
        end

        if (!halt) begin
            $display("FAIL [noralite_soc]: Timed out after %0d cycles without halting!", cycles);
            $finish(1);
        end

        if ($test$plusargs("CHECK_SMOKE")) begin
            if (uut.noralite_dmem.mem[0] !== 32'd15) begin
                $display("FAIL [noralite_soc]: Expected RAM[0]=15, got %0d", uut.noralite_dmem.mem[0]);
                $finish(1);
            end
        end

        if ($test$plusargs("CHECK_RISCV")) begin
            if (uut.noralite_cpu.cpu_regfile.reg_out[3] !== 32'd1) begin
                $display("FAIL [riscv-test]: Failed at test case #%0d", uut.noralite_cpu.cpu_regfile.reg_out[3]);
                $finish(1);
            end
        end

        $display("PASS: NORAlite SoC executed program and halted in %0d cycles!", cycles);
        $finish(0);
    end
endmodule