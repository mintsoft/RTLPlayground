// #define DEBUG

#include "cmd_parse_util.h"
#include "cmd_parse_1.h"
#include "cmd_parse_stp.h"
#include "cmd_parse_health.h"
#include "rtl837x_flash.h"
#include "version.h"
#include "../rtl837x_common.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __xdata uint32_t second_counter;
extern volatile __xdata uint32_t ticks;
extern __xdata uint8_t flash_buf[FLASH_BUF_SIZE];
extern __xdata struct flash_region_t flash_region;
extern __xdata char passwd[21];

// Buffer for writing to flash 0x1fd000, copy to 0x1fe000
__xdata uint8_t cmd_buffer[CMD_BUF_SIZE];

__xdata	char save_cmd;

// These variables combined create a Fixed-capacity vector/bounded buffer.
// `N_WORDS`: The total number of command arguments that can be tracked.
// `cmd_words_len` stores the number of arguments found inside `cmd_buffer`
// `cmd_words_b` stores the index into `cmd_buffer`, check `cmd_words_len` is index is valid.
__xdata uint8_t cmd_words_len;
__xdata uint8_t cmd_words_b[N_WORDS];

// Error set by commands
__xdata uint8_t cmd_status;

// Pointer to custom error message
__code const char * __xdata cmd_err_str;

// Whether to use permit old format as well
// set only for boot
__xdata uint8_t cmd_back_compat;

// The first word of a command
#define VERBS(X) \
	X("debug",   cmd_parse_debug) \
	X("feature", cmd_parse_feature) \
	X("lag",     cmd_parse_lag) \
	X("help",    cmd_parse_help) \
	X("show",    cmd_parse_show) \
	X("port",    cmd_parse_port) \
	X("status",  cmd_parse_status) \
	X("stp",     cmd_parse_stp) \
	X("system",  cmd_parse_system) \
	X("vlan",    cmd_parse_vlan) \
	X("history", cmd_parse_history)
CMD_PARSER_TABLE(top_level_verbs, VERBS);

// Identify command
void cmd_parser(void) __banked
{
}

// Parse command into words
// cmd_words_len contains the number of words found.
// cmd_words_b[] contains only start of a word offset.
// Returns the parsing status via `cmd_status`-variable.
void cmd_tokenize(void) __banked
{
}

#define FLASH_READ_BURST_SIZE 0x100
#define PASSWORD "1234"

#if CONFIG_LEN % FLASH_READ_BURST_SIZE
	#error "CONFIG_LEN not a multiple of FLASH_READ_BURST_SIZE"
#endif
void execute_config(void) __banked
{
}


// Execute multiple commands
// If a command is too long or can't be tokenized, remaining commands are not executed
// Returns the status via `cmd_status`-variable.
void execute_commands(__xdata uint8_t *p) __banked {
}
