// File: rtl/soc/mmio.v
// Description: The Memory-Mapped I/O module in Verilog. It assigns
//              a portion of memory addresses to hardware peripheral
//              registers for the CPU to read and write devices, using
//              normal load/store instructions. Takes in the 1-bit clock
//              and reset signals, 1-bit write-enabled signal from the
//              address decoder, and 32-bit byte address and write data
//              from the CPU. Returns a 32-bit read data back to the decoder,
//              and a 1-bit status output for program termination.
module mmio(
    input wire clk,
    input wire rst,
    input wire we,
    input wire [31:0] addr,
    input wire [31:0] wdata,
    output wire [31:0] rdata,
    output reg halt
);
    assign rdata = 32'b0;

    always_ff @(posedge clk) begin
        if (rst) begin
            halt <= 1'b0;
        end
        else if (we && addr[7:0] == 8'h08) begin
            halt <= 1'b1; 
        end
    end

    `ifndef SYNTHESIS
        always @(posedge clk) begin
            if (!rst && we) begin
                case (addr[7:0])
                    8'h00: $write("%c", wdata[7:0]);
                    8'h04: $display("[MMIO] %0d (0x%h)", $signed(wdata), wdata);
                    default: begin end
                endcase
            end
        end
    `endif
endmodule