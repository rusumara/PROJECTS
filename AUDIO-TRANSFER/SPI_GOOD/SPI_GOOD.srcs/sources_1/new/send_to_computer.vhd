----------------------------------------------------------------------------------
-- Company: 
-- Engineer: 
-- 
-- Create Date: 12.12.2025 12:27:45
-- Design Name: 
-- Module Name: send_to_computer - Behavioral
-- Project Name: 
-- Target Devices: 
-- Tool Versions: 
-- Description: 
-- 
-- Dependencies: 
-- 
-- Revision:
-- Revision 0.01 - File Created
-- Additional Comments:
-- 
----------------------------------------------------------------------------------


library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

-- Uncomment the following library declaration if using
-- arithmetic functions with Signed or Unsigned values
--use IEEE.NUMERIC_STD.ALL;

-- Uncomment the following library declaration if instantiating
-- any Xilinx leaf cells in this code.
--library UNISIM;
--use UNISIM.VComponents.all;

entity send_to_computer is
    Port (
        clk: in STD_LOGIC;
        uart_tx : out STD_LOGIC;
        spi_sck : in STD_LOGIC;
        spi_mosi: in STD_LOGIC;
        spi_miso: out STD_LOGIC;
        spi_ss : in STD_LOGIC;
        led : out STD_LOGIC_VECTOR(7 downto 0)
       );
    
end send_to_computer;

architecture Behavioral of send_to_computer is

signal rx_byte      : std_logic_vector(7 downto 0); -- Data received from SPI Slave
    signal ready        : std_logic;                    -- Ready pulse from SPI Slave
    signal busy         : std_logic;                    -- Busy status from UART TX
    signal rx_byte_reg  : std_logic_vector(7 downto 0); -- Register to hold data for UART
    signal tx_start_sig : std_logic := '0';
    
  constant LED_DIV_MAX : integer := 50_000_000; -- 100MHz / 50M = 2 Hz blink
    signal led_counter   : integer range 0 to LED_DIV_MAX := 0;
    signal led_toggle    : std_logic := '0';

begin
spi_slave_inst : entity work.slave 
        port map(
            clk         => clk,
            spi_sck     => spi_sck,
            spi_mosi    => spi_mosi,
            spi_miso    => spi_miso,
            spi_ss      => spi_ss,
            rx_data     => rx_byte,
            data_ready  => ready
        );
     
  spi_miso<= '0';
  uart_inst : entity work.uart_tx
        port map(
            clk         => clk,
            tx_start    => tx_start_sig,
            tx_data     => rx_byte_reg,
            tx_serial   => uart_tx,
            tx_busy     => busy
        );
        
       --move from spi to uart  
   process(clk)
    begin
        if rising_edge(clk) then
            -- Default the start signal to LOW (only assert for one cycle)
            tx_start_sig <= '0'; 

            -- Condition to start transmission: 
            -- 1. A new byte is READY from the SPI slave (Arduino).
            -- 2. The UART is NOT BUSY (ready for a new byte).
            if ready = '1' and busy = '0' then
                -- Latch the new sample into the UART buffer
                rx_byte_reg  <= rx_byte; 
                
                -- Trigger the UART to begin transmission
                tx_start_sig <= '1'; 
            end if;

        end if;
    end process;
    
    
    --led clock divider
    process(clk)
    begin
        if rising_edge(clk) then
            if led_counter = LED_DIV_MAX - 1 then
                led_counter <= 0;
                led_toggle <= not led_toggle;
            else
                led_counter <= led_counter + 1;
            end if;
        end if;
    end process;

    -- Assign Control Signals to LEDs for Debugging (Per our previous plan)
    led(0) <= ready;           -- LED 0: Should be ON/rapidly flashing if SPI is working (high Fs)
    led(1) <= busy;            -- LED 1: UART Busy status
    led(2) <= tx_start_sig;    -- LED 2: Should pulse high every time a byte is sent
    led(3) <= led_toggle;      -- LED 3: Slow 2 Hz blink (proves clock is running)
    led(7 downto 4) <= rx_byte; -- Display the most recent audio sample byte

end Behavioral;
