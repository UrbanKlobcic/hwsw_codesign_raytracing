-- altera vhdl_input_version vhdl_2008
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;


LIBRARY lpm;
USE lpm.lpm_components.all;

entity ci_mul is
	port (
		clk   : in std_logic;
		clk_en : in std_logic;
		reset : in std_logic;
		
		dataa : in std_logic_vector(31 downto 0); 
		datab : in std_logic_vector(31 downto 0);
		result : out std_logic_vector(31 downto 0)
	);
end entity;


architecture arch of ci_mul is 

signal product_r : std_logic_vector(63 downto 0);

begin

	MULT_CORE : LPM_MULT
	generic map(
		LPM_WIDTHA => 32,
		LPM_WIDTHB => 32,
		LPM_WIDTHP => 64,
		LPM_REPRESENTATION => "SIGNED",
		LPM_PIPELINE => 2
	)
	port map(
		DATAA => dataa,
		DATAB => datab,
		ACLR => reset,
		CLOCK => clk,
		CLKEN => clk_en,
		RESULT => product_r
	);

	--have to shift due to Q16.16
	result <= product_r(47 downto 16);
	
end architecture;


