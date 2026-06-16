library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.NUMERIC_STD.ALL;

entity slave is
    Port(
        clk        : in  STD_LOGIC;                       -- FPGA 100 MHz
        spi_sck    : in  STD_LOGIC;          --spi clock             
        spi_mosi   : in  STD_LOGIC;            -- data
        spi_miso   : out STD_LOGIC;            -- data back to arduino but not used 
        spi_ss     : in  STD_LOGIC;                       -- chip select
        rx_data    : out STD_LOGIC_VECTOR(7 downto 0);    -- Received byte
        data_ready : out STD_LOGIC                        -- Pulse = byte done
    );
end slave;

architecture Behavioral of slave is

    -- 3-stage synchronizers
    signal sck_sync  : std_logic_vector(2 downto 0) := (others => '0');
    signal ss_sync   : std_logic_vector(2 downto 0) := (others => '1');
    signal mosi_sync : std_logic_vector(2 downto 0) := (others => '0');

    signal sck_rise  : std_logic := '0';
    signal bit_cnt   : integer range 0 to 7 := 0;

    signal shift_reg : std_logic_vector(7 downto 0) := (others => '0');
    signal ready_int : std_logic := '0';

begin

    --------------------------------------------------------------------
    -- Synchronize async SPI signals
    --------------------------------------------------------------------
    process(clk)
    begin
        if rising_edge(clk) then
            sck_sync  <= sck_sync(1 downto 0) & spi_sck;
            ss_sync   <= ss_sync(1 downto 0)  & spi_ss;
            mosi_sync <= mosi_sync(1 downto 0) & spi_mosi;
        end if;
    end process;

    -- Detect rising edge of SPI SCK
    sck_rise <= '1' when (sck_sync(2 downto 1) = "01") else '0';

    --------------------------------------------------------------------
    -- Shift register (SPI MODE 0)
    --------------------------------------------------------------------
    process(clk)
    begin
        if rising_edge(clk) then
            ready_int <= '0';

            if ss_sync(2) = '0' then   -- Slave active
                if sck_rise = '1' then
                    shift_reg <= shift_reg(6 downto 0) & mosi_sync(2);

                    if bit_cnt = 7 then
                        bit_cnt   <= 0;
                        ready_int <= '1';
                    else
                        bit_cnt <= bit_cnt + 1;
                    end if;
                end if;
            else
                bit_cnt <= 0;
            end if;
        end if;
    end process;

    rx_data    <= shift_reg;
    data_ready <= ready_int;

    spi_miso <= '0'; -- not used

end Behavioral;
