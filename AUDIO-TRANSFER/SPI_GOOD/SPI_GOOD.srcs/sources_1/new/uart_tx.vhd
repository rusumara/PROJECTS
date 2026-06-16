library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.NUMERIC_STD.ALL;

entity uart_tx is
    Port (
        clk       : in  std_logic;          -- 100 MHz clock
        tx_start  : in  std_logic;          -- start sending
        tx_data   : in  std_logic_vector(7 downto 0);
        tx_serial : out std_logic;          -- UART TX output
        tx_busy   : out std_logic
    );
end uart_tx;

architecture Behavioral of uart_tx is
    constant BAUD_RATE : integer := 115200;
    constant CLK_FREQ  : integer := 100_000_000;
    constant BIT_TICKS : integer := CLK_FREQ / BAUD_RATE; -- 868 cycles per bit
    
    signal counter   : integer range 0 to BIT_TICKS := 0;
    signal bit_index : integer range 0 to 9 := 0;
    signal shifter   : std_logic_vector(9 downto 0) := (others => '1');
    signal active    : std_logic := '0';
    
begin
    process(clk)
    begin
        if rising_edge(clk) then
            
            -- Start new transmission
            if (tx_start = '1' and active = '0') then
                -- Frame: START(0) + DATA[7:0] + STOP(1)
                shifter <= '1' & tx_data & '0';
                bit_index <= 0;
                counter <= 0;
                active <= '1';
            
            -- Transmitting
            elsif active = '1' then
                if counter < BIT_TICKS - 1 then
                    counter <= counter + 1;
                else
                    -- Bit period complete
                    counter <= 0;
                    
                    if bit_index < 9 then
                        bit_index <= bit_index + 1;
                    else
                        -- All 10 bits sent (start + 8 data + stop)
                        active <= '0';
                        bit_index <= 0;
                    end if;
                end if;
            end if;
            
        end if;
    end process;
    
    -- Output current bit or idle high
    tx_serial <= '1' when active = '0' else shifter(bit_index);
    tx_busy <= active;
    
end Behavioral;