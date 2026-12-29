/*
 * Shared helpers of the command parser: word comparison, number, port, IP and
 * MAC argument parsing, and the IP/MAC printers.
 */

#include "cmd_parse_util.h"
#include "rtl837x_common.h"
#include "rtl837x_port.h"
#include "machine.h"
#include "../rtl837x_common.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __code const struct machine machine;
extern __code const char * __xdata cmd_err_str;

// Temporary for str to hex convertion value.
// Support up to 32_bits.
__xdata uint8_t hexvalue[4] = { 0 };

__xdata uint8_t ip[4];
__xdata uint8_t ip_prefix;
__xdata uint8_t mac_parse_result[6];

__xdata uint16_t atoi_results_short;
__xdata uint8_t atoi_results_u8;

uint8_t cmd_compare(uint8_t start, __code const uint8_t * cmd)
{
}


/* Converts ascii-hex array into value.
	returns number of hexvalue[] entries has been written.
	return value = 0 means error.
*/
uint8_t atoi_hex(uint8_t idx)
{
}


// Returns 0 or the number of digits taken into account for conversion.
// Stops at any non-digit '0'-'9' char or more than 3 bytes.
uint8_t atoi_byte(uint8_t idx)
{
}


// Returns 0 or the number of digits taken into account for conversion.
// Stops at any non-digit '0'-'9' char or bytes is more then 5.
uint8_t atoi_short(uint8_t idx)
{
}
// parses into a uint8_t and asserts the whole word is a number
// returns 0 if not
uint8_t atoi_byte_word(uint8_t idx)
{
}

// parses into a short and asserts the whole word is a number
// returns 0 if not
uint8_t atoi_short_word(uint8_t idx)
{
}

/* Parse, validate and translate phys_to_log_port physical port argument.
 * The CPU-port, i.e. port 0, is not a valid argument.
 * returns 0 when on parser error or invalid value.
 * returns non-zero number of characters consumed.
 * Store the value in atoi_results_u8.
 */
uint8_t cmd_arg_port(uint8_t idx)
{
}


// Same as cmd_arg_port() but additionally check for trailing SPACE or NUL.
// returns 0 when on parser error or invalid value or no SPACE or no NUL.
// returns non-zero number of characters consumed including the SPACE.
uint8_t cmd_arg_port_separator(uint8_t idx)
{
}

// Same as cmd_arg_port_separator() but additionally allow CPU-port.
// returns 0 when on parser error or invalid value or no SPACE or no NUL.
// returns number of characters consumed including the SPACE.
uint8_t cmd_arg_port_cpu_separator(uint8_t idx)
{
}


// check if the cmd_buffer[idx] is a SPACE.
__bit cmd_is_space(uint8_t idx)
{
}

// check if the cmd_buffer[idx] is a SPACE or NUL.
__bit cmd_is_space_or_nul(uint8_t idx)
{
}

// Parse an IPv4 address
// returns 0 when on parse error or invalid value or it don't ends with SPACE or NUL.
// returns non-zero number of characters consumed including the SPACE.
uint8_t parse_ip(uint8_t idx)
{
}

/*
 * Parse an address in the format of: 192.168.10.10/24
 */
uint8_t parse_ip_with_cidr(uint8_t idx)
{
}

// Prints an IPv4 address.
void print_ip(__xdata uint8_t * ptr) __banked
{
}

// Prints a MAC address.
void print_mac(__xdata uint8_t *ptr) __banked
{
}

// Parses a MAC address "aa:bb:cc:dd:ee:ff" (":" or "-" separators) from
// cmd_buffer starting at idx into the global mac_parse_result[6]. Each octet
// must be exactly two hex digits with a separator between octets and nothing
// trailing, so repeated separators, missing digits or a trailing hex digit are
// rejected. Returns the number of bytes consumed, or 0 on error.
uint8_t parse_mac(uint8_t idx)
{
}

void cmd_error(__code const char *msg)
{
}

uint8_t name_char(uint8_t c)
{
}

static inline uint8_t isnumber(uint8_t l)
{
}

static inline uint8_t isletter(uint8_t l)
{
}

// find the index for the callback function in the list
uint8_t cmd_match(uint8_t start, __code const cmd_str *list)
{
}

/* Calls the handler whose name matches word `word`. Use cmd_execute(). */
void cmd_execute_(uint8_t word, __code const cmd_str *names, __code const cmd_fn *fns)
{
}
