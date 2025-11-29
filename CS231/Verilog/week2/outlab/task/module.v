module getNextState (
    input [2:0] currentState,
    output [2:0] nextState
);

    
endmodule

module threeBitCounter (
    input clk,
    input reset,
    output reg [2:0] count  
);

endmodule

module counterToLights (
    input [2:0] count,
    output [2:0] rgb
);

endmodule

module rgbLighter (
    input clk,
    input reset,
    output reg [2:0] rgb
);

endmodule
