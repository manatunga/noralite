// File: rtl/gates/nor_gate.v
// Description: A 2-input NOR gate module in Verilog. Outputs a high signal (1)
//              only when both inputs are low (0).
module nor_gate(
    input wire a,
    input wire b,
    output wire out
);
    assign out = ~(a | b);
endmodule