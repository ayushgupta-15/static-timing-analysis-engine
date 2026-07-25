create_clock -name CLK -period 5.0 [get_ports CLK]
set_input_delay 0.0 -clock CLK [get_ports IN]
set_output_delay 0.0 -clock CLK [get_ports OUT]
