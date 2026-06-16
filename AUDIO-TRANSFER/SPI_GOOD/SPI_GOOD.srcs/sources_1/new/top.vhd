library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.NUMERIC_STD.ALL;

entity top is
    Port(
        clk       : in  STD_LOGIC;                    -- 100 MHz clock
        led       : out STD_LOGIC_VECTOR(7 downto 0);
        spi_sck   : in  STD_LOGIC;
        spi_mosi  : in  STD_LOGIC;
        spi_miso  : out STD_LOGIC;
        spi_ss    : in  STD_LOGIC;
        uart_tx   : out STD_LOGIC
    );
end top;

architecture Behavioral of top is

    signal rx_byte : std_logic_vector(7 downto 0);
    signal ready   : std_logic;
    signal busy    : std_logic;
    signal rx_byte_reg : std_logic_vector(7 downto 0);
signal tx_start_sig : std_logic:= '0';

begin

    --------------------------------------------------------------------
    -- SPI SLAVE
    --------------------------------------------------------------------
    spi_slave_inst : entity work.slave 
        port map(
            clk        => clk,
            spi_sck    => spi_sck,
            spi_mosi   => spi_mosi,
            spi_miso   => spi_miso,
            spi_ss     => spi_ss,
            rx_data    => rx_byte,
            data_ready => ready
        );


    --------------------------------------------------------------------
    -- UART TRANSMIT
    --------------------------------------------------------------------
    uart_inst : entity work.uart_tx
        port map(
            clk       => clk,
            tx_start  => tx_start_sig,
            tx_data   => rx_byte_reg,
            tx_serial => uart_tx,
            tx_busy   => busy
        );
        
       
        

    --------------------------------------------------------------------
    -- LED monitor
    --------------------------------------------------------------------
    process(clk)
    begin
        if rising_edge(clk) then
            if ready = '1' then
                led <= rx_byte;
            end if;
        end if;
    end process;
    
process(clk)
    begin
        if rising_edge(clk) then
            
            if ready = '1' and busy = '0' then 
                rx_byte_reg  <= rx_byte;
                
                tx_start_sig <= '1';
                
            else 
                tx_start_sig <= '0';
            end if;

          
        end if;
    end process;

end Behavioral;
