#include "rtl837x_flash.h"
#include "version.h"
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
// Parse command into words
// cmd_words_len contains the number of words found.
// cmd_words_b[] contains only start of a word offset.
void cmd_tokenize(void) __banked
	print_string("Tokenizing command\n");
	print_string_x(&cmd_buffer[0]);
	write_char('<'); write_char('\n');
	uint8_t line_ptr = 0;
	uint8_t is_white = 1;
	uint8_t word = 0;
		c = cmd_buffer[line_ptr];
			// Store the word count
			cmd_words_len = word;
		if (line_ptr == CMD_BUF_SIZE - 1) {
			cmd_words_b[word++] = line_ptr;
			if (word >= N_WORDS) {
				cmd_words_len = 0;
				print_string("\nSyntax error: too many arguments.");
#define FLASH_READ_BURST_SIZE 0x100
#define PASSWORD "1234"
#if CONFIG_LEN % FLASH_READ_BURST_SIZE
	#error "CONFIG_LEN not a multiple of FLASH_READ_BURST_SIZE"
void execute_config(void) __banked
	__xdata uint32_t pos = CONFIG_START;
	__xdata uint8_t pages_left = CONFIG_LEN / FLASH_READ_BURST_SIZE;
	// Set default password, it can be overwritten in the configuration file
	strtox(passwd, PASSWORD);
	uint8_t cmd_idx = 0;
	uint8_t skipping = 0;
		flash_region.addr = pos;
		flash_region.len = FLASH_READ_BURST_SIZE;
		flash_read_bulk(flash_buf);
		__xdata uint8_t cfg_idx = 0;
			if (cmd_idx >= (CMD_BUF_SIZE - 1)) {
				cmd_buffer[cmd_idx] = NUL;
				print_string("ERROR: Command too long, skipped: ");
				print_string_x(cmd_buffer);
			c = flash_buf[cfg_idx++];
					cmd_buffer[cmd_idx] = NUL;
						cmd_tokenize();
					goto config_done;
				cmd_buffer[cmd_idx] = c;
		} while (cfg_idx);
		pos += FLASH_READ_BURST_SIZE;
	} while(pages_left);
	// Start saving commands to cmd_history
	clear_command_history();
// Execute multiple commands
// If a command is too long or can't be tokenized, remaining commands are not executed
void execute_commands(__xdata uint8_t *p) __banked {
	uint8_t cmd_idx = 0;
				cmd_buffer[cmd_idx] = NUL;
				cmd_tokenize();
			if (cmd_idx < (CMD_BUF_SIZE - 1)) {
				cmd_buffer[cmd_idx++] = *p;
				cmd_buffer[CMD_BUF_SIZE - 1] = NUL;
				print_string("ERROR: Command too long: ");
				print_string_x(cmd_buffer);
