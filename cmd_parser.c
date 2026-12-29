/*
 * A Command parser for RTL Switch configuration
 */

// #define DEBUG
// #define REGDBG 1

#include <8051.h>
#include "cmd_parser.h"
#include "rtl837x_common.h"
#include "rtl837x_port.h"
#include "rtl837x_flash.h"
#include "rtl837x_phy.h"
#include "rtl837x_regs.h"
#include "rtl837x_sfr.h"
#include "rtl837x_stp.h"
#include "rtl837x_lacp.h"
#include "rtl837x_igmp.h"
#include "rtl837x_bandwidth.h"
#include "rtl837x_lldp.h"
#include "rtl837x_storm.h"
#include "rtl837x_trap.h"
#include "rtl837x_cabletest.h"
#include "sfp.h"
#include "dhcp.h"
#include "syslog.h"
#include "httpd/sessions.h"
#include "dns.h"
#include "ntp.h"
#include "uip/uip.h"
#include "version.h"

#include "machine.h"
#include "rtl837x_leds.h"
#include "phy.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __code const struct machine machine;
extern __xdata bool stp_enabled;
extern __code const uint8_t log_to_phys_port[9];
extern __xdata bool lldp_enabled;

extern __xdata uint32_t second_counter;
extern volatile __xdata uint32_t ticks;
extern volatile __xdata uint8_t sfr_data[4];

extern __code const uint8_t * __code const greeting;
extern __code const uint8_t * __code const hex;

extern __xdata uint8_t flash_buf[FLASH_BUF_SIZE];
extern __xdata struct flash_region_t flash_region;

extern __xdata char passwd[21];

extern __xdata uint16_t session_timeout;

extern __xdata struct dhcp_state dhcp_state;

__xdata uint8_t vlan_names[VLAN_NAMES_SIZE];
__xdata uint16_t vlan_ptr;

__xdata char port_names[9][PORT_NAME_SIZE];

extern __xdata uint16_t management_vlan;
extern __xdata struct uip_eth_addr uip_ethaddr;
__xdata uint8_t gpio_last_value[8] = { 0 };

// Temporatly for str to hex convertion value.
// Support up to 32_bits.
__xdata uint8_t hexvalue[4] = { 0 };


// Buffer for writing to flash 0x1fd000, copy to 0x1fe000
__xdata uint8_t cmd_buffer[CMD_BUF_SIZE];

__xdata	char save_cmd;

__xdata uint8_t ip[4];
__xdata uint8_t mac_parse_result[6];

/* Scratch for parse_syslog(), in xdata: a local here would take internal RAM
 * the linker has none of. */
__xdata uint8_t  syslog_port_was_on;

// These variables combined create a Fixed-capacity vector/bounded buffer.
// `N_WORDS`: The total number of command arguments that can be tracked.
// `cmd_words_len` stores the number of arguments found inside `cmd_buffer`
// `cmd_words_b` stores the index into `cmd_buffer`, check `cmd_words_len` is index is valid.
#define N_WORDS 15
__xdata uint8_t cmd_words_len;
__xdata uint8_t cmd_words_b[N_WORDS];

__xdata uint8_t cmd_history[CMD_HISTORY_SIZE];
__xdata uint16_t cmd_history_ptr;

// Error set by commands
__xdata uint8_t err_status;

__xdata uint16_t atoi_results_short;
__xdata uint8_t atoi_results_u8;


static void print_temperature(uint16_t reg)
{
	int16_t v;

	reg_read(reg);
	v = SFR_DATA_U16;
	if (v < 0) {
		write_char('-');
		v = -v;
	}
	itoa(v >> 7);
	write_char('.');
	itoa(((v & 0x7f) * 10) >> 7);
	print_string(" C\n");
}


void parse_temp(void)
{
	print_string("\nChip temperature: ");
	print_temperature(RTL837X_TM_RESULT);
	print_string("At power-on:      ");
	print_temperature(RTL837X_TM_RESULT_POWERON);
}


// Parse command into words
// cmd_words_len contains the number of words found.
// cmd_words_b[] contains only start of a word offset.
// Returns the parsing status via `err_status`-variable.
void cmd_tokenize(void) __banked
{
#ifdef DEBUG
	print_string("Tokenizing command\n");
	print_string_x(&cmd_buffer[0]);
	write_char('<'); write_char('\n');
#endif
	err_status = ERR_OK;
	uint8_t line_ptr = 0;
	uint8_t is_white = 1;
	uint8_t word = 0;
	uint8_t c = 0;

	while(1) {
		c = cmd_buffer[line_ptr];
		
		if (c == NUL) {
			// Store the word count
			cmd_words_len = word;
			break;
		}

		if (line_ptr == CMD_BUF_SIZE - 1) {
			err_status = ERR_CMD_TOO_LONG;
			return;
		}

		if (is_white && c != ' ') {
			is_white = 0;

			cmd_words_b[word++] = line_ptr;
			if (word >= N_WORDS) {
				cmd_words_len = 0;
				print_string("\nSyntax error: too many arguments.");
				err_status = ERR_TOO_MANY_ARGUMENTS;
				return;
			}
		} else if (c == ' ') {
			is_white = 1;
		}

		line_ptr++;
	}
}


// Identify command
void cmd_parser(void) __banked
{
#ifdef DEBUG
	print_long(ticks);
	print_string("Parsing command\n");
	print_string_x(&cmd_buffer[0]);
	write_char('<'); write_char('\n');
	print_string("CMD-words: ");
	print_byte(cmd_words_len); write_char(' ');
	print_byte(cmd_words_b[0]); write_char(' ');
	print_byte(cmd_words_b[1]); write_char(' ');
	print_byte(cmd_words_b[2]); write_char(' ');
	print_byte(cmd_words_b[3]); write_char(' ');
	print_byte(cmd_words_b[4]); write_char(' ');
	print_byte(cmd_words_b[5]); write_char(' ');
	print_byte(cmd_words_b[6]); write_char('\n');
#endif
	if (cmd_words_len >= 1) {
		if (cmd_compare(0, "stat")) {
			port_stats_print();
		} else if (cmd_compare(0, "temp")) {
			parse_temp();
		} else if (cmd_compare(0, "history")) {
			__xdata uint16_t p = (cmd_history_ptr + 1) & CMD_HISTORY_MASK;
			__xdata uint8_t found_begin = 0;
//			print_string("History ptr: ");
//			print_short(cmd_history_ptr); write_char('\n');
			while (p != cmd_history_ptr) {
//				print_short(p); write_char(' ');
				if (!cmd_history[p] || cmd_history[p] == '\n')
					found_begin = 1;
				if (found_begin && cmd_history[p])
					write_char(cmd_history[p]);
				p = (p + 1) & CMD_HISTORY_MASK;
			}
		else {
			cmd_error("Unknown command\n");
		}


		if (save_cmd && cmd_words_len && err_status == ERR_OK) {
			// Find end of the cmd-buffer, looking for the NUL-byte.
			uint8_t i = cmd_words_b[cmd_words_len - 1];
			do {
				i++;
			} while(cmd_buffer[i] != NUL);

			// Copy last cmd-buffer to history.
			cmd_history_ptr = (cmd_history_ptr + i) & CMD_HISTORY_MASK;
			__xdata uint16_t p = cmd_history_ptr;
			cmd_history[cmd_history_ptr] = '\n';
			cmd_history_ptr = (cmd_history_ptr + 1) & CMD_HISTORY_MASK;
			do {
				i--;
				cmd_history[--p & CMD_HISTORY_MASK] = cmd_buffer[i];
			} while (i);
		}
	}
}

void clear_command_history(void) __banked
{
	for (cmd_history_ptr = 0; cmd_history_ptr < CMD_HISTORY_SIZE; cmd_history_ptr++)
		cmd_history[cmd_history_ptr] = 0;
	cmd_history_ptr = 0;
	return;
}


#define FLASH_READ_BURST_SIZE 0x100
#define PASSWORD "1234"

#if CONFIG_LEN % FLASH_READ_BURST_SIZE
	#error "CONFIG_LEN not a multiple of FLASH_READ_BURST_SIZE"
#endif
void execute_config(void) __banked
{
	__xdata uint32_t pos = CONFIG_START;
	__xdata uint8_t pages_left = CONFIG_LEN / FLASH_READ_BURST_SIZE;

	// Set default password, it can be overwritten in the configuration file
	strtox(passwd, PASSWORD);
	save_cmd = 0;

	uint8_t cmd_idx = 0;
	uint8_t skipping = 0;
	do {
		flash_region.addr = pos;
		flash_region.len = FLASH_READ_BURST_SIZE;
		flash_read_bulk(flash_buf);

		__xdata uint8_t cfg_idx = 0;
		uint8_t c = 0;
		do {
			if (cmd_idx >= (CMD_BUF_SIZE - 1)) {
				cmd_buffer[cmd_idx] = NUL;
				print_string("ERROR: Command too long, skipped: ");
				print_string_x(cmd_buffer);
				write_char('\n');
				cmd_idx = 0;
				skipping = 1;
			}
			c = flash_buf[cfg_idx++];
			if (c == 0 || c == '\n' || c == '\r') {
				if (skipping) {
					skipping = 0;
				} else {
					cmd_buffer[cmd_idx] = NUL;
					if (cmd_idx) {
						cmd_tokenize();
						if (err_status == ERR_OK)
							cmd_parser();
					}
				}
				if (c == 0)
					goto config_done;
				cmd_idx = 0;
				continue;
			}

			if (!skipping) {
				cmd_buffer[cmd_idx] = c;
				cmd_idx++;
			}
		} while (cfg_idx);

		pages_left--;
		pos += FLASH_READ_BURST_SIZE;
	} while(pages_left);

config_done:
	// Start saving commands to cmd_history
	clear_command_history();
	save_cmd = 1;
}

// Execute multiple commands
// If a command is too long or can't be tokenized, remaining commands are not executed
// Returns the status via `err_status`-variable.
void execute_commands(__xdata uint8_t *p) __banked {
	__xdata uint8_t failed = ERR_OK;
	err_status = ERR_OK;
	uint8_t cmd_idx = 0;
	while (1) {
		if (*p == 0 || *p == '\n' || *p == '\r') {
			if (cmd_idx) {
				cmd_buffer[cmd_idx] = NUL;
				cmd_tokenize();
				if (err_status != ERR_OK)
					return;
				cmd_parser();
				if (failed == ERR_OK)
					failed = err_status;
			}
			if (*p == 0) {
				err_status = failed;
				return;
			}
			cmd_idx = 0;
		} else {
			if (cmd_idx < (CMD_BUF_SIZE - 1)) {
				cmd_buffer[cmd_idx++] = *p;
			} else {
				cmd_buffer[CMD_BUF_SIZE - 1] = NUL;
				print_string("ERROR: Command too long: ");
				print_string_x(cmd_buffer);
				write_char('\n');
				err_status = ERR_CMD_TOO_LONG;
				return;
			}
		}
		p++;
	};
}
