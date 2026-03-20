-- altera vhdl_input_version vhdl_2008
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

library lpm;
USE lpm.lpm_components.all;

LIBRARY altera_mf;
USE altera_mf.altera_mf_components.all;

entity avalon_mm_sqrt is
	port (
		clk   : in std_logic;
		res_n : in std_logic;
		
		--memory mapped slave
		address   : in  std_logic_vector(0 downto 0);
		write     : in  std_logic;
		read      : in  std_logic;
		writedata : in  std_logic_vector(31 downto 0);
		readdata  : out std_logic_vector(31 downto 0)
	);
end entity;

architecture rtl of avalon_mm_sqrt is


	--sigals 
	signal rst : std_logic;
	signal sqrt_data_in : std_logic_vector(47 downto 0) := (others => '0');
	signal sqrt_result_out : std_logic_vector(23 downto 0);

	signal vpipe : std_logic_vector(15 downto 0);
	signal rdreq : std_logic;
	signal wrreq : std_logic;

	signal empty : std_logic;
	signal fifo_empty_data : std_logic_vector(31 downto 0) := (others => '0');
	signal fifo_data_in : std_logic_vector(31 downto 0) := (others => '0');
	signal fifo_output_data : std_logic_vector(31 downto 0);

	signal pipline_bit : std_logic := '0';

	signal read_r : std_logic;
	signal write_r : std_logic; 
  
  begin
	rst <= not res_n;
	sqrt_data_in(47 downto 16) <= writedata;

	u_sqrt : altsqrt
	  generic map (
		pipeline     => 16,
		q_port_width => 24,
		width        => 48
	  )
	  port map (
		aclr      => rst,        
		clk       => clk,         
		ena       => '1',
		radical   => sqrt_data_in,
		q         => sqrt_result_out,
		remainder => open
	  );

	fifo_data_in(23 downto 0) <= sqrt_result_out;

   	pipline_bit <= '1' when (address = "0" and write = '1') else '0';
	
	pipeline : process(all) 
	begin 
		if res_n = '0' then
			vpipe <= (others => '0');
			read_r <= '0';
			write_r <= '0';
		elsif rising_edge(clk) then
			if read_r = '1' then
				read_r <= '0';
			else 
				read_r <= read;
			end if;
			write_r <= write;
			vpipe <= vpipe(14 downto 0) & pipline_bit;
		end if;
	end process;

	--logic for fifo
	wrreq <= vpipe(15);

	--read logic
	rdreq <= '1' when (address = "1" and read_r = '1') else '0'; --read = '1' and 
	fifo_empty_data(0) <= empty;
	readdata <= fifo_empty_data when (address = "0" and read_r = '1') else fifo_output_data; --0 sends back the empty flag, 1 sends back the fifo output data

	-- fifo: collect ready sqrt products
	u_fifo : entity work.alt_fwft_fifo
	generic map(
		DATA_WIDTH => 32,
		NUM_ELEMENTS => 48
	)
	port map (
		aclr  => rst,
		clock   => clk,
		data  => fifo_data_in,
		rdreq    => rdreq,
		wrreq    => wrreq,
		empty => empty,
		full => open,
		q     => fifo_output_data
	);
  
  end architecture;
