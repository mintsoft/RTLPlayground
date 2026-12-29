#include "rtl837x_common.h"
#include "rtl837x_port.h"
#include "machine.h"
#pragma codeseg BANK2
#pragma constseg BANK2
extern __code const struct machine machine;
// Support up to 32_bits.
__xdata uint8_t hexvalue[4] = { 0 };
__xdata uint8_t ip[4];
__xdata uint8_t mac_parse_result[6];
__xdata uint16_t atoi_results_short;
__xdata uint8_t atoi_results_u8;
uint8_t cmd_compare(uint8_t start, __code const uint8_t * cmd)
	if (cmd_words_len == 0 || start > (cmd_words_len - 1)) {
	uint8_t i = cmd_words_b[start];
		uint8_t c = cmd[j];
		uint8_t b = cmd_buffer[i];
		// cmd is guaranteed to be NUL-terminated.
	} while (i < CMD_BUF_SIZE);
/* Converts ascii-hex array into value.
	returns number of hexvalue[] entries has been written.
	return value = 0 means error.
uint8_t atoi_hex(uint8_t idx)
	uint8_t h_idx = 0;
		c = cmd_buffer[idx];
		// swap hex nibbles
		if ((uint8_t)(c - '0') < 10) {
		hexvalue[h_idx >> 1] = val;
		hexvalue[h_idx >> 1] <<= 4;
		hexvalue[3] = hexvalue[3] >> 4 | (hexvalue[2] << 4);
		hexvalue[2] = hexvalue[2] >> 4 | (hexvalue[1] << 4);
		hexvalue[1] = hexvalue[1] >> 4 | (hexvalue[0] << 4);
	return ((h_idx + 1) >> 1);
// Returns 0 or the number of digits taken into account for conversion.
// Stops at any non-digit '0'-'9' char or more than 3 bytes.
uint8_t atoi_byte(uint8_t idx)
	uint8_t * ptr = &cmd_buffer[idx];
		uint8_t val = *ptr++ - '0';
		if (num > 25 || (num == 25 && val > 5) || cnt >= 3)
	atoi_results_u8 = num;
// Returns 0 or the number of digits taken into account for conversion.
// Stops at any non-digit '0'-'9' char or bytes is more then 5.
uint8_t atoi_short(uint8_t idx)
	atoi_results_short = 0;
	uint8_t *ptr = &cmd_buffer[idx];
		uint8_t val = *ptr++ - '0';
		if (atoi_results_short > 6553 || (atoi_results_short == 6553 && val > 5) || cnt >= 5)
		atoi_results_short = (atoi_results_short * 10) + val;
/* Parse, validate and translate phys_to_log_port physical port argument.
 * The CPU-port, i.e. port 0, is not a valid argument.
 * returns 0 when on parser error or invalid value.
 * returns non-zero number of characters consumed.
 * Store the value in atoi_results_u8.
	uint8_t port = cmd_buffer[idx] - '0';
	port = phys_to_log_port(port);
	if ((int8_t)port < 0)
	atoi_results_u8 = port;
// returns 0 when on parser error or invalid value or no SPACE or no NUL.
// returns non-zero number of characters consumed including the SPACE.
		uint8_t c = cmd_buffer[idx];
// returns 0 when on parser error or invalid value or no SPACE or no NUL.
// returns number of characters consumed including the SPACE.
	if (ret == 0 && cmd_buffer[idx] == '0') {
		atoi_results_u8 = CPU_LOGICAL_PORT;
		uint8_t c = cmd_buffer[idx];
// check if the cmd_buffer[idx] is a SPACE.
	return cmd_buffer[idx] == ' ';
// check if the cmd_buffer[idx] is a SPACE or NUL.
	uint8_t c = cmd_buffer[idx];
// Parse an IPv4 address
// returns 0 when on parse error or invalid value or it don't ends with SPACE or NUL.
// returns non-zero number of characters consumed including the SPACE.
uint8_t parse_ip(uint8_t idx)
	uint8_t idx_start = idx;
		ret = atoi_byte(idx);
		ip[b++] = atoi_results_u8;
		ret = cmd_buffer[idx];
	return idx - idx_start;
	print_string("Error in IP format\n");
// Prints an IPv4 address.
void print_ip(__xdata uint8_t * ptr) __banked
// Prints a MAC address.
void print_mac(__xdata uint8_t *ptr) __banked
		print_byte(num);
// Parses a MAC address "aa:bb:cc:dd:ee:ff" (":" or "-" separators) from
// cmd_buffer starting at idx into the global mac_parse_result[6]. Each octet
// must be exactly two hex digits with a separator between octets and nothing
// trailing, so repeated separators, missing digits or a trailing hex digit are
// rejected. Returns the number of bytes consumed, or 0 on error.
uint8_t parse_mac(uint8_t idx)
		__bit again = true;
			c = cmd_buffer[idx++];
			// force swap-instr.
		mac_parse_result[b++] = v;
		c = cmd_buffer[idx++];
	if (c < 0x20 || c > 0x7e || c == '"' || c == '\\')
