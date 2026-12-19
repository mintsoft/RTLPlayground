#include "cmd_parse_1.h"
#include "cmd_parse_util.h"
#include "cmd_parse_2_debug.h"
#include "cmd_parse_2_feature.h"
#include "cmd_parse_2_system.h"
#include "cmd_parse_2_lag.h"
#include "cmd_parse_2_port.h"
#include "cmd_parse_2_stp.h"
#include "cmd_parse_2_vlan.h"
#include "cmd_parse_stp.h"
#include "../machine.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __xdata struct dhcp_state dhcp_state;
extern __code const struct machine machine;
extern __xdata struct flash_region_t flash_region;
extern __xdata bool lldp_enabled;
extern __xdata uint16_t management_vlan;
extern __xdata char passwd[21];
extern __xdata uint8_t sfr_data[4];
extern __xdata uint16_t session_timeout;
extern __code const uint8_t * __code const hex;

__xdata uint8_t vlan_names[VLAN_NAMES_SIZE];
__xdata char port_names[9][PORT_NAME_SIZE];
__xdata uint16_t vlan_ptr;
__xdata uint8_t gpio_last_value[8] = { 0 };
__xdata uint8_t cmd_history[CMD_HISTORY_SIZE];
__xdata uint16_t cmd_history_ptr;

void cmd_parse_history(void)
{
}

void clear_command_history(void) __banked {
}

// Append the command line just executed to the history. The caller checks save_cmd and cmd_status.
void cmd_history_save(void)
{
}

#define DEBUG_CMDS(X) \
	X("dns",    cmd_parse_debug_dns) \
	X("leds",   cmd_parse_debug_leds) \
	X("flash",  cmd_parse_debug_flash) \
	X("gpio",   cmd_parse_debug_gpio) \
	X("phyget", cmd_parse_debug_phyget) \
	X("physet", cmd_parse_debug_physet) \
	X("regget", cmd_parse_debug_regget) \
	X("regset", cmd_parse_debug_regset) \
	X("rnd",    cmd_parse_debug_rnd) \
	X("sds",    cmd_parse_debug_sds) \
	X("sdsget", cmd_parse_debug_sdsget) \
	X("sdsset", cmd_parse_debug_sdsset)
CMD_PARSER_TABLE(debug_cmds, DEBUG_CMDS);

// debug [dns|leds|...]
void cmd_parse_debug(void)
{
	cmd_at_least_words(2);
	cmd_execute(1, debug_cmds);
}

#define FEATURE_CMDS(X) \
	X("igmp", cmd_parse_feature_igmp) \
	X("lldp", cmd_parse_feature_lldp) \
	X("stp",  cmd_parse_feature_stp)
CMD_PARSER_TABLE(feature_cmds, FEATURE_CMDS);

// feature [igmp|lldp|stp] ...
void cmd_parse_feature(void)
{
	cmd_at_least_words(2);
	cmd_execute(1, feature_cmds);
}

// lag 1 [show|...]
void cmd_parse_lag(void)
{
	cmd_at_least_words(3);

	if (atoi_byte_word(cmd_words_b[1]) != 1 || atoi_results_u8 > 4 || atoi_results_u8 < 1)
		return;

	cmd_parse_lag_NUMBER();
}

void cmd_parse_help(void)
{
}

void cmd_parse_status(void)
{
}

void print_temperature(uint16_t reg)
{
}

void cmd_parse_port(void)
{
	cmd_at_least_words(2);

	if (cmd_arg_port_separator(cmd_words_b[1]) == 0)
		return;

	if (!MACHINE_PORT_VALID(atoi_results_u8) || machine.log_to_phys_port[atoi_results_u8] == NOP) {
		cmd_status = CMD_ERR_INVALID_ARGUMENT;
		return;
	}

	// This is the point to add protections for ports in a lag if
	// we decide to block them and move them to the other place

	cmd_parse_port_NUMBER();
}

// stp
void cmd_parse_stp(void)
{
	cmd_parse_stp__();
}

// show
void cmd_parse_show(void)
{
}

#define SYSTEM_CMDS(X) \
	X("dns",             cmd_parse_system_dns) \
	X("dst",             cmd_parse_system_dst) \
	X("factory-reset",   cmd_parse_system_factory_reset) \
	X("hostname",        cmd_parse_system_hostname) \
	X("ip",              cmd_parse_system_ip) \
	X("mac",             cmd_parse_system_mac) \
	X("mac-table",       cmd_parse_system_mac_table) \
	X("mgmt-vlan",       cmd_parse_system_mgmt_vlan) \
	X("ntp",             cmd_parse_system_ntp) \
	X("password",        cmd_parse_system_password) \
	X("reboot",          cmd_parse_system_reboot) \
	X("session-timeout", cmd_parse_system_session_timeout) \
	X("syslog",          cmd_parse_system_syslog) \
	X("version",         cmd_parse_system_version)
CMD_PARSER_TABLE(system_cmds, SYSTEM_CMDS);

// system [dns|dst...]
void cmd_parse_system(void)
{
	cmd_at_least_words(2);
	cmd_execute(1, system_cmds);
}

// vlan 1 <xxxx>
void cmd_parse_vlan(void)
{
	cmd_at_least_words(2);

	vlan_settings.vlan = 0;
	vlan_settings.members = 0;
	vlan_settings.tagged = 0;

	if (atoi_short_word(cmd_words_b[1]) == 0)
		return;

	if (atoi_results_short > 4094 || atoi_results_short == 0)
		return;

	vlan_settings.vlan = atoi_results_short;

	cmd_parse_vlan_NUMBER();
}

/*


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
		} else if (cmd_compare(0, "stat")) {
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
*/
