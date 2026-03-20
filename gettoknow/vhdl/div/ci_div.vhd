-- altera vhdl_input_version vhdl_2008
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;


library lpm;
use lpm.lpm_components.all;

entity ci_div is
	port (
		clk   : in std_logic;
		clk_en : in std_logic;
		reset : in std_logic;
		
		dataa : in std_logic_vector(31 downto 0); 
		datab : in std_logic_vector(31 downto 0);
		result : out std_logic_vector(31 downto 0);

		start : in std_logic;
		done : out std_logic;
		
		n : in std_logic_vector(0 downto 0)
	);
end entity;

architecture arch of ci_div is
	-- state signals div write
	type state_wr_t is (IDLE_WR, BUSY_WR, END_WR);

	type div_wr_r is record
		state : state_wr_t;
		clken : std_logic;
		wrreq : std_logic;
		done : std_logic;
		vpipe : std_logic_vector(47 downto 0);
	end record;

	signal s_wr, s_wr_nxt : div_wr_r;

	-- state signals div read
	type state_rd_t is (IDLE_RD, BUSY_RD, END_RD);

	type div_rd_r is record
		state : state_rd_t;
		rdreq : std_logic;
		done : std_logic;
	end record;

	signal s_rd, s_rd_nxt : div_rd_r;

	constant div_wr_state_reset_c : div_wr_r := (
		state => IDLE_WR,
		clken => '0',
		wrreq => '0',
		done => '0',
		vpipe => (others => '0')
	);

	constant div_rd_state_reset_c : div_rd_r := (
		state => IDLE_RD,
		rdreq => '0',
		done => '0'
	);

	-- divider component signals
	signal numer_in : std_logic_vector (47 downto 0) := (others => '0');
	signal div_out : std_logic_vector (47 downto 0);
	signal clken : std_logic;

	-- fifo component signals
	signal rdreq : std_logic;
	signal wrreq : std_logic;
	signal empty : std_logic;
	signal data : std_logic_vector (31 downto 0);

begin

	u_div : LPM_DIVIDE
		generic map (
		LPM_WIDTHN        => 48,          -- numerator width
		LPM_WIDTHD        => 32,          -- denominator width
		LPM_NREPRESENTATION => "SIGNED",
		LPM_DREPRESENTATION => "SIGNED",
		LPM_PIPELINE      => 48,          -- 48 piplined division
		LPM_HINT          => "SPEED"
		)
		port map (
		NUMER  	=> numer_in,
		DENOM  	=> datab,
		QUOTIENT  => div_out,
		CLOCK  	=> clk,
		CLKEN  	=> '1',
		ACLR   	=> reset
		);
		numer_in(47 downto 16) <= dataa;

	u_fifo : entity work.alt_fwft_fifo
		generic map(
			DATA_WIDTH => 32,
			NUM_ELEMENTS => 48
		)
		port map (
			aclr  => reset,
			clock   => clk,
			data  => data,
			rdreq    => rdreq,
			wrreq    => wrreq,
			empty => empty,
			full => open,
			q     => result
		);

	-- register part of fsm
	state_register : process(clk, reset)
	begin
		if (reset = '1') then
			s_wr <= div_wr_state_reset_c;
			s_rd <= div_rd_state_reset_c;
		
		elsif (rising_edge(clk)) then
			s_wr <= s_wr_nxt;
			s_rd <= s_rd_nxt;
		end if;
	
	end process;

	-- combinatorial part of fsm
	next_state_logic : process(all)
		variable vpipe : std_logic_vector(47 downto 0);
		variable empty_pipe : std_logic_vector(46 downto 0) := (others => '0');
	begin

		-- default signals
		s_wr_nxt <= (
			state => s_wr.state,
			clken => '1',
			wrreq => '0',
			done => '0',
			vpipe => s_wr.vpipe
		);

		s_rd_nxt <= (
			state => s_rd.state,
			rdreq => '0',
			done => '0'
		);

		-- shift the pipe bit
		vpipe := s_wr.vpipe(46 downto 0) & '0';

		-- check for new instructions div write
		if (start = '1' and n = "0") then
			s_wr_nxt.done <= '1';
			vpipe(0) := '1';
		end if;

		-- fsm state divide read
		case s_rd.state is
			when IDLE_RD =>
				if(start = '1' and n = "1") then
					s_rd_nxt.state <= BUSY_RD;
				end if;
			when BUSY_RD =>
				if(empty = '0') then
					s_rd_nxt.state <= END_RD;
					s_rd_nxt.done <= '1';
				end if;
			when END_RD =>
				s_rd_nxt.state <= IDLE_RD;
				s_rd_nxt.rdreq <= '1';
		end case;

		-- fsm state divide write
		case s_wr.state is
			when IDLE_WR => 
				if (start = '1' and n = "0") then
					s_wr_nxt.state <= BUSY_WR;
				else
					s_wr_nxt.clken <= '0';
				end if;
			when BUSY_WR =>
				if(s_wr.vpipe(47) = '1') then
					s_wr_nxt.state <= END_WR;
					s_wr_nxt.wrreq <= '1';
				end if;
			when END_WR => 
				if(s_wr.vpipe(47) = '1') then
					s_wr_nxt.wrreq <= '1';
				elsif (s_wr.vpipe(46 downto 0) = empty_pipe) then
					s_wr_nxt.state <= IDLE_WR;
				else
					s_wr_nxt.state <= BUSY_WR;
				end if;
		end case; 
		
		s_wr_nxt.vpipe <= vpipe;

	end process;

	-- output signals	
	clken <= start or s_wr.clken; 
	done <= s_wr.done or s_rd.done; -- done goes high when we write operands or when we present result on the output

	data <= div_out(31 downto 0);
	wrreq <= s_wr.wrreq;
	rdreq <= s_rd.rdreq;


end architecture;

