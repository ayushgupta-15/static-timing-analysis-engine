read_liberty minlib.lib
read_verilog reconvergent.v
link_design reconvergent
read_sdc constraints.sdc
report_checks -path_delay max -digits 4
