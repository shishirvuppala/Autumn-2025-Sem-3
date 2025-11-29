module Encrypt(
    input [63:0]  plaintext  ,
    input [63:0]  secretKey  ,
    output [63:0] ciphertext 
);

endmodule

module Round(
    input  [63:0] currentState ,
    input  [63:0] roundKey     ,
    output [63:0] nextState    
);

endmodule

module SBox(
    input [3:0]in ,
    output [3:0]out
);

endmodule

module NextKey(
    input  [63:0] currentKey,
    output [63:0] nextKey
);

endmodule

module ShiftRows(
    input  [63:0] currentState ,
    output [63:0] nextState    
);

endmodule

module AddRoundKey(
    input  [63:0] currentState ,
    input  [63:0] roundKey     ,
    output [63:0] nextState    
);

endmodule
