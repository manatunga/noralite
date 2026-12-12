module tb_mmio;

    reg         clk;
    reg         rst;
    reg         we;
    reg  [31:0] addr;
    reg  [31:0] wdata;
    wire [31:0] rdata;
    wire        halt;

    mmio uut (
        .clk(clk),
        .rst(rst),
        .we(we),
        .addr(addr),
        .wdata(wdata),
        .rdata(rdata),
        .halt(halt)
    );

    initial clk = 1'b0;
    always #5 clk = ~clk;

    task write_mmio(
        input        val_we,
        input [31:0] val_addr,
        input [31:0] val_wdata
    );
        begin
            we    = val_we;
            addr  = val_addr;
            wdata = val_wdata;
            @(posedge clk);
            #1;
            we = 1'b0;
        end
    endtask

    initial begin
        rst   = 1'b1;
        we    = 1'b0;
        addr  = 32'd0;
        wdata = 32'd0;

        // 1. Synchronous reset clears halt to 0 and rdata is always 0
        @(posedge clk);
        #1;
        rst = 1'b0;
        if (halt !== 1'b0 || rdata !== 32'd0) begin
            $display("FAIL [mmio reset]: expected halt=0, rdata=0 | got halt=%b, rdata=%h", halt, rdata);
            $finish(1);
        end

        // 2. Write characters "OK\n" to 0x1000_0000 (8'h00) -> should NOT trigger halt
        write_mmio(1'b1, 32'h1000_0000, 32'd79); // 'O'
        write_mmio(1'b1, 32'h1000_0000, 32'd75); // 'K'
        write_mmio(1'b1, 32'h1000_0000, 32'd10); // '\n'
        if (halt !== 1'b0) begin
            $display("FAIL [mmio char]: halt triggered unexpectedly!");
            $finish(1);
        end

        // 3. Write integer 42 to 0x1000_0004 (8'h04) -> should NOT trigger halt
        write_mmio(1'b1, 32'h1000_0004, 32'd42);
        if (halt !== 1'b0) begin
            $display("FAIL [mmio int]: halt triggered unexpectedly!");
            $finish(1);
        end

        // 4. we=0 write to 0x1000_0008 (8'h08) MUST be ignored (halt stays 0)
        write_mmio(1'b0, 32'h1000_0008, 32'd1);
        if (halt !== 1'b0) begin
            $display("FAIL [mmio we=0]: halt triggered when we=0!");
            $finish(1);
        end

        // 5. Valid write (we=1) to 0x1000_0008 (8'h08) MUST latch halt=1
        write_mmio(1'b1, 32'h1000_0008, 32'd1);
        if (halt !== 1'b1) begin
            $display("FAIL [mmio halt]: expected halt=1, got %b", halt);
            $finish(1);
        end

        // 6. Reset clears halt back to 0
        rst = 1'b1;
        @(posedge clk);
        #1;
        if (halt !== 1'b0) begin
            $display("FAIL [mmio post-halt reset]: expected halt=0, got %b", halt);
            $finish(1);
        end

        $display("PASS: All mmio test cases passed!");
        $finish(0);
    end
endmodule
