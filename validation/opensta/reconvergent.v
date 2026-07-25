module reconvergent (IN, CLK, OUT);
  input IN, CLK;
  output OUT;
  wire N1, N2;

  INV U1 (.A(IN), .Y(N1));
  NAND2 U2 (.A(IN), .B(N1), .Y(N2));
  DFF U3 (.CLK(CLK), .D(N2), .Q(OUT));
endmodule
