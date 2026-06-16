## SPI via JA Header
set_property PACKAGE_PIN J1 [get_ports spi_sck]
set_property IOSTANDARD LVCMOS33 [get_ports spi_sck]
set_property CLOCK_DEDICATED_ROUTE FALSE [get_nets spi_sck_IBUF]

set_property PACKAGE_PIN L2 [get_ports spi_mosi]
set_property IOSTANDARD LVCMOS33 [get_ports spi_mosi]

set_property PACKAGE_PIN J2 [get_ports spi_miso]
set_property IOSTANDARD LVCMOS33 [get_ports spi_miso]

set_property PACKAGE_PIN G2 [get_ports spi_ss]
set_property IOSTANDARD LVCMOS33 [get_ports spi_ss]

## 100 MHz onboard clock
set_property PACKAGE_PIN W5 [get_ports clk]
set_property IOSTANDARD LVCMOS33 [get_ports clk]

##Reset button
set_property PACKAGE_PIN U18 [get_ports reset]
set_property IOSTANDARD LVCMOS33 [get_ports reset]

##uart connection 
set_property PACKAGE_PIN A18 [get_ports uart_tx] 
set_property IOSTANDARD LVCMOS33 [get_ports uart_tx]


## LEDs
set_property PACKAGE_PIN U16 [get_ports {led[0]}]
set_property PACKAGE_PIN E19 [get_ports {led[1]}]
set_property PACKAGE_PIN U19 [get_ports {led[2]}]
set_property PACKAGE_PIN V19 [get_ports {led[3]}]
set_property PACKAGE_PIN W18 [get_ports {led[4]}]
set_property PACKAGE_PIN W16 [get_ports {led[5]}]
set_property PACKAGE_PIN V17 [get_ports {led[6]}]
set_property PACKAGE_PIN U17 [get_ports {led[7]}]
set_property IOSTANDARD LVCMOS33 [get_ports led[*]]
