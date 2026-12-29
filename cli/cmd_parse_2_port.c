#include "cmd_parse_2_port.h"
#include "cmd_parse_2_stp.h"
#include "../rtl837x_common.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __xdata bool lldp_enabled;
extern __code const struct machine machine;

static __code const char * __code const storm_types[STORM_TYPES] = { "bcast", "mcast", "ucast", "umcast" };

// port <port> <keyword> ...
#define PORT_CMDS(X) \
	X("show",            cmd_parse_port_NUMBER_show) \
	X("name",            cmd_parse_port_NUMBER_name) \
	X("cabletest",       cmd_parse_port_NUMBER_cabletest) \
	X("speed",           cmd_parse_port_NUMBER_speed) \
	X("down",            cmd_parse_port_NUMBER_down) \
	X("up",              cmd_parse_port_NUMBER_up) \
	X("mtu",             cmd_parse_port_NUMBER_mtu) \
	X("lldp",            cmd_parse_port_NUMBER_lldp) \
	X("stp",             cmd_parse_port_NUMBER_stp) \
	X("stp-edge",        cmd_parse_port_NUMBER_stp_edge) \
	X("stp-cost",        cmd_parse_port_NUMBER_stp_cost) \
	X("stp-p2p",         cmd_parse_port_NUMBER_stp_p2p) \
	X("stp-priority",    cmd_parse_port_NUMBER_stp_priority) \
	X("stp-guard",       cmd_parse_port_NUMBER_stp_guard) \
	X("stp-filter",      cmd_parse_port_NUMBER_stp_filter) \
	X("pvid",            cmd_parse_port_NUMBER_pvid) \
	X("untagged",        cmd_parse_port_NUMBER_untagged) \
	X("tagged",          cmd_parse_port_NUMBER_tagged) \
	X("remove-untagged", cmd_parse_port_NUMBER_remove_untagged) \
	X("remove-tagged",   cmd_parse_port_NUMBER_remove_tagged) \
	X("isolation",       cmd_parse_port_NUMBER_isolation) \
	X("mirror-from",     cmd_parse_port_NUMBER_mirror_from) \
	X("eee",             cmd_parse_port_NUMBER_eee) \
	X("bw",              cmd_parse_port_NUMBER_bw) \
	X("storm",           cmd_parse_port_NUMBER_storm) \
	X("ingress-filter",  cmd_parse_port_NUMBER_ingress_filter) \
	X("pause",           cmd_parse_port_NUMBER_pause)
CMD_PARSER_TABLE(port_cmds, PORT_CMDS);

void cmd_parse_port_NUMBER(void)
{
}

// port 1 show
void cmd_parse_port_NUMBER_show(void)
{
}

// port 1 name hello
void cmd_parse_port_NUMBER_name(void)
{
}

// port 1 cabletest [run|show]
void cmd_parse_port_NUMBER_cabletest(void)
{
}

void cmd_parse_port_NUMBER_cabletest_show(void)
{
}
void cmd_parse_port_NUMBER_cabletest_run(void)
{
}

void set_phy_speed(void)
{
}

void set_sfp_speed(int8_t slot)
{
}

//port 1 speed <x> <duplex>
void cmd_parse_port_NUMBER_speed(void)
{
}

//port 1 down
void cmd_parse_port_NUMBER_down(void)
{
}

//port 1 up
void cmd_parse_port_NUMBER_up(void)
{
}

//port 1 mtu 1500
void cmd_parse_port_NUMBER_mtu(void)
{
}

//port 1 lldp [permit|block]
void cmd_parse_port_NUMBER_lldp(void)
{
}

//port 1 stp [on|off|mcheck]
void cmd_parse_port_NUMBER_stp(void)
{
}

// port 1 stp-edge [on|auto|off]
void cmd_parse_port_NUMBER_stp_edge(void)
{
}

// port 1 stp-cost [auto|1234]
void cmd_parse_port_NUMBER_stp_cost(void)
{
}

// port 1 stp-p2p [on|auto|off]
void cmd_parse_port_NUMBER_stp_p2p(void)
{
}

// port 1 stp-priority 1234
void cmd_parse_port_NUMBER_stp_priority(void)
{
}

// port 1 stp-guard [bpdu|root|none]
void cmd_parse_port_NUMBER_stp_guard(void)
{
}

// port 1 stp-filter [on|off]
void cmd_parse_port_NUMBER_stp_filter(void)
{
}

// port 1 pvid 4
// this permits setting to pvid 0 to drop all untagged
void cmd_parse_port_NUMBER_pvid(void)
{
}

// port 1 untagged 3
void cmd_parse_port_NUMBER_untagged(void)
{
}

// port 1 remove-tagged 4
void cmd_parse_port_NUMBER_tagged(void)
{
}

// port 1 untagged 3
void cmd_parse_port_NUMBER_remove_untagged(void)
{
}

// port 1 remove-tagged 4
void cmd_parse_port_NUMBER_remove_tagged(void)
{
}

// port 9 isolation limit-to
void cmd_parse_port_NUMBER_isolation(void)
{
}

// port 1 isolation show
void cmd_parse_port_NUMBER_isolation_show(void)
{
}
// port 1 isolation off
void cmd_parse_port_NUMBER_isolation_off(void)
{
}

// port 1 isolation limit-to 2 3 4
void cmd_parse_port_NUMBER_isolation_limit_to(void)
{
}

// port x mirror-from [none|show]
// port x mirror-from ports 2 3 4 5]
void cmd_parse_port_NUMBER_mirror_from(void)
{
}

// port 1 mirror-from none
void cmd_parse_port_NUMBER_mirror_from_none(void)
{
}

// port 1 mirror-from show
void cmd_parse_port_NUMBER_mirror_from_show(void)
{
}

// port x mirror-from ports 3 4 5
void cmd_parse_port_NUMBER_mirror_from_ports(void)
{
}

// port 1 eee [show|disable|speed]
void cmd_parse_port_NUMBER_eee(void)
{
}

void cmd_parse_port_NUMBER_eee_speed(void)
{
}

// port 1 bw [in|out|show]
void cmd_parse_port_NUMBER_bw(void)
{
}

uint8_t cmd_parse_port_NUMBER_bw_in_fc_HEX(__xdata uint32_t *bw)
{
}

// port 1 bw in fc ffff
void cmd_parse_port_NUMBER_bw_in_drop(void)
{
}

// port 1 bw in fc ffff
void cmd_parse_port_NUMBER_bw_in_fc(void)
{
}

// port 1 bw in [drop|fc|off] <hex>
void cmd_parse_port_NUMBER_bw_in(void)
{
}

//port 1 bw out [off|limit] <hex>
void cmd_parse_port_NUMBER_bw_out(void)
{
}

// port 1 bw out limit ffff
void cmd_parse_port_NUMBER_bw_out_limit(void)
{
}

// port 1 bw-storm [bcast|mcast|ucast|umcast] <val> [pps|kbps]
// port 1 bw-storm [bcast|mcast|ucast|umcast] off
void cmd_parse_port_NUMBER_storm(void)
{
}

// port 1 ingress-filter x
void cmd_parse_port_NUMBER_ingress_filter(void)
{
}

// port 1 pause [tx-only|tx-only|auto|off]
void cmd_parse_port_NUMBER_pause(void)
{
}

bool sfp_print_measurements(uint8_t sfp)
{
}

/*


bool vlan_ingress_mode_parse(char c, __xdata vlan_ingress_mode_t *mode)
{
	switch (c) {
	case 'u':
		*mode = VLAN_UNTAGGED;
		return true;
	case 't':
		*mode = VLAN_TAGGED;
		return true;
	case 'a':
		*mode = VLAN_ALL;
		return true;
	default:
		*mode = VLAN_INVALID;
		return false;
	}
}

void parse_ingress(void)
{
	if (cmd_words_len < 2) {
		goto err;
	}
	uint8_t log_port = 0;
	__xdata vlan_ingress_mode_t mode = VLAN_INVALID;
	uint8_t idx = cmd_words_b[1];

	if (vlan_ingress_mode_parse(cmd_buffer[idx++], &mode)) {
		if (!cmd_is_space_or_nul(idx))
			goto err;
		// Setting mode for all ports at once
		for (log_port = MACHINE_MIN_PORT; log_port <= MACHINE_MAX_PORT; log_port++) {
			if (!port_ingress_filter(log_port, mode)) {
				cmd_error("cannot set the ingress filter for port "); print_phys_port(log_port); write_char('\n');
				return;
			}
		}
		print_string("All ports ingress filter set to: ");
		print_port_ingress_filter_mode(mode); write_char('\n');
	} else {
		for(uint8_t w = 1; w < cmd_words_len; w++) {
			idx = cmd_words_b[w];
			uint8_t ret = cmd_parse_port(idx);
			if (ret != 1) {
				cmd_error("Invalid physical port number\n");
				continue;
			}
			log_port = atoi_results_u8;
			idx += ret;

			if (!vlan_ingress_mode_parse(cmd_buffer[idx++], &mode) || !cmd_is_space_or_nul(idx)) {
				cmd_error("Invalid ingress mode for port "); print_phys_port(log_port); print_string(" in ingress command\n");
				goto err;
			}
			if (!port_ingress_filter(log_port, mode)) {
				cmd_error("cannot set the ingress filter for port "); print_phys_port(log_port); write_char('\n');
				return;
			}
			print_string("Port "); print_phys_port(log_port);
			print_string(" ingress filter set to: ");
			print_port_ingress_filter_mode(mode); write_char('\n');
		}
	}
	return;
err:
	cmd_error("ingress [p]<u/t/a>...\n");
}


void parse_port(void)
{
	if (cmd_words_len < 3) {
		cmd_error("\nUsage:" \
					 "\nport <port> [show|on|off]" \
					 "\nport <port> [10m|100m|1g|2g5|duplex] [half|full]" \
					 "\nport <port> lldp [block|permit]" \
					 "\nport <port> cabletest [show]" \
					 "\nport <port> name [custom port name]\n");
		return;
	}

	if (cmd_parse_port_separator(cmd_words_b[1]) == 0) {
		cmd_error("Invalid port number\n");
		return;
	}
	phy_settings.port = atoi_results_u8;

	print_string("Logical Port: "); print_byte(phy_settings.port); write_char('\n');
	phy_settings.duplex = PHY_DUPLEX_BOTH;

	if (cmd_compare(2, "show")) {
		print_string("Name: ");
		print_string_x(port_names[phy_settings.port]);
		if (port_to_sds_usage(phy_settings.port) != SDS_SFP) {
			phy_show(phy_settings.port);
		} else {
			write_char('\n');
		}
		port_media_show(phy_settings.port);
	} else if (cmd_compare(2, "name")) {
		uint8_t i = 0;
		while ( cmd_words_len > 3 && (i < PORT_NAME_SIZE-1) && (cmd_buffer[cmd_words_b[3] + i] != NUL) ) {
			port_names[phy_settings.port][i] = name_char(cmd_buffer[cmd_words_b[3] + i]);
			i++;
		}
		port_names[phy_settings.port][i] = NUL;
		print_string("\nName set to: \"");
		print_string_x(port_names[phy_settings.port]);
		print_string("\"\n");
	} else if (cmd_compare(2, "lldp")) {
		if (cmd_compare(3, "block")){
			if (lldp_enabled)
				lldp_shutdown((uint16_t)1 << phy_settings.port);
			lldp_logical_port_status &= ~((uint16_t)1 << phy_settings.port);
		} else if (cmd_compare(3, "permit")) {
			lldp_logical_port_status |= (uint16_t)1 << phy_settings.port;
		} else {
			cmd_error("Unknown port <port> lldp [block|permit] command\n");
		}
	} else if (port_to_sds_usage(phy_settings.port) == SDS_SFP) {
		print_string(" is SFP no PHY information available.\n");
	} else if (cmd_compare(2, "cabletest")) {
		if (cmd_words_len > 3 && cmd_compare(3, "show"))
			cabletest_show();
		else
			cabletest_run();
	} else if (cmd_compare(2, "10m")) {
		print_string(" 10M\n");
		phy_settings.speed = PHY_SPEED_10M;
		if (cmd_compare(3, "half"))
			phy_settings.duplex = PHY_DUPLEX_HALF;
		else if (cmd_compare(3, "full"))
			phy_settings.duplex = PHY_DUPLEX_FULL;
		phy_set_speed();
	} else if (cmd_compare(2, "100m")) {
		print_string(" 100M\n");
		phy_settings.speed = PHY_SPEED_100M;
		if (cmd_compare(3, "half"))
			phy_settings.duplex = PHY_DUPLEX_HALF;
		else if (cmd_compare(3, "full"))
			phy_settings.duplex = PHY_DUPLEX_FULL;
		phy_set_speed();
	} else if (cmd_compare(2, "10g")) {
		print_string(" 10G\n");
		phy_settings.speed = PHY_SPEED_10G;
		phy_set_speed();
	} else if (cmd_compare(2, "5g")) {
		print_string(" 5G\n");
		phy_settings.speed = PHY_SPEED_5G;
		phy_set_speed();
	} else if (cmd_compare(2, "2g5")) {
		print_string(" 2.5G\n");
		phy_settings.speed = PHY_SPEED_2G5;
		phy_set_speed();
	} else if (cmd_compare(2, "1g")) {
		print_string(" 1G\n");
		phy_settings.speed = PHY_SPEED_1G;
		phy_set_speed();
	} else if (cmd_compare(2, "auto")) {
		print_string(" AUTO\n");
		phy_settings.speed = PHY_SPEED_AUTO;
		phy_set_speed();
	} else if (cmd_compare(2, "off")) {
		print_string(" OFF\n");
		phy_settings.speed = PHY_OFF;
		phy_set_speed();
	} else if (cmd_compare(2, "on")) {
		print_string(" ON\n");
		phy_settings.speed = PHY_SPEED_AUTO;
		phy_set_speed();
	} else if (cmd_compare(2, "duplex")) {
		print_string(" DUPLEX\n");
		if (cmd_compare(3, "full")) {
			phy_settings.duplex = PHY_DUPLEX_FULL;
		} else if (cmd_compare(3, "half")) {
			phy_settings.duplex = PHY_DUPLEX_HALF;
		} else {
			cmd_error("Usage: port <port> duplex full|half\n");
			return;
		}
		phy_set_duplex();
	} else {
		cmd_error("Unknown port command\n");
	}
}


void parse_mtu(void)
{
	uint8_t p;

	if (cmd_compare(1, "show")) {
		for (p = MACHINE_MIN_PORT; p <= MACHINE_MAX_PORT; p++) {
			reg_read_m(RTL8373_REG_MAC_L2_PORT_MAX_LEN + ((uint16_t) p << 8));
			uint16_t mtu = SFR_DATA_U16 & 0x3fff;
			print_string("Port "); print_phys_port(p);
			write_char(' '); print_short(mtu); write_char('\n');
		}
		return;
	}
	if (cmd_words_len != 3)
		goto err;

	if (cmd_parse_port_separator(cmd_words_b[1]) == 0)
		goto err;

	p = atoi_results_u8;
	print_byte(p);

	if (atoi_short(cmd_words_b[2]) == 0 || atoi_results_short < 64 || atoi_results_short > 0x3fff) {
		cmd_error("MTU must be 64..16383\n");
		return;
	}
	REG_WRITE(RTL8373_REG_MAC_L2_PORT_MAX_LEN + ((uint16_t) p << 8), (atoi_results_short >> 10) & 0xf, (atoi_results_short >> 2) & 0xff,
		  ((atoi_results_short & 0x3) << 6) | ((atoi_results_short >> 8) & 0x3f), atoi_results_short & 0xff);
	write_char('\n');
	return;

err:
	cmd_error("mtu [port] [size]\n");
	return;
}

bool sfp_print_measurements(uint8_t sfp)
{
	if (!sfp_read_block(sfp, 92, 1))
		return false;

	print_string("Options: "); print_byte(sfp_buf[0]); write_char('\n');
	if (!(sfp_options[sfp] & 0x40))
		return true;
	if (!sfp_read_block(sfp, 224, 16))
		return false;
	print_string("Temp: "); print_byte(sfp_buf[0]); print_byte(sfp_buf[1]); write_char('\n');
	print_string("Vcc: "); print_byte(sfp_buf[2]); print_byte(sfp_buf[3]); write_char('\n');
	print_string("TX Bias: "); print_byte(sfp_buf[4]); print_byte(sfp_buf[5]); write_char('\n');
	print_string("TX Power: "); print_byte(sfp_buf[6]); print_byte(sfp_buf[7]); write_char('\n');
	print_string("RX Power: "); print_byte(sfp_buf[8]); print_byte(sfp_buf[9]); write_char('\n');
	print_string("Laser: "); print_byte(sfp_buf[10]); print_byte(sfp_buf[11]); write_char('\n');
	print_string("State: "); print_byte(sfp_buf[14]); write_char('\n');

	return true;
}


void parse_sfp(void)
{
	uint8_t slot;
	uint8_t port;

	if (cmd_words_len != 1 && cmd_words_len != 3)
		goto err;

	if (cmd_words_len == 1) {
		for (slot = 0; slot < 2; slot++) {
			if (machine.sds_settings[slot].usage != SDS_SFP)
				continue;

			port = slot ? MAC_SDS1 : MAC_SDS0;
			print_string("\nPort "); print_phys_port(port);
			if (gpio_pin_test(machine.sds_settings[slot].sds_settings_t.sfp.pin_detect)) {
				print_string(" - empty\n");
				continue;
			}
			if (!sfp_read_block(slot, 11, 2)) {
				print_string(" - I2C read failed on this slot\n");
				continue;
			}
			print_string(" - Rate: "); print_byte(sfp_buf[1]);
			print_string("  Encoding: "); print_byte(sfp_buf[0]);
			write_char('\n');
			if (!sfp_print_info(slot) || !sfp_print_measurements(slot))
				print_string("I2C read failed on this slot\n");
		}
		return;
	}
	uint8_t ret = cmd_parse_port_separator(cmd_words_b[1]);
	port = atoi_results_u8;
	if (ret == 0) {
		cmd_error("Illegal SFP slot number\n");
		return;
	}

	int8_t sds = port_to_sds(port);
	if (sds < 0 || machine.sds_settings[sds].usage != SDS_SFP) {
		cmd_error("This is not SFP port\n");
		return;
	}

	slot = (uint8_t)sds;
	if (cmd_compare(2, "10g")) {
		print_string(" 10G\n");
		sfp_speed[slot] = SFP_SPEED_10G;
	} else if (cmd_compare(2, "2g5")) {
		print_string(" 2.5G\n");
		sfp_speed[slot] = SFP_SPEED_2G5;
	} else if (cmd_compare(2, "1g")) {
		print_string(" 1G\n");
		sfp_speed[slot] = SFP_SPEED_1G;
	} else if (cmd_compare(2, "100m")) {
		print_string(" 100M\n");
		sfp_speed[slot] = SFP_SPEED_100M;
	} else if (cmd_compare(2, "auto")) {
		print_string(" AUTO\n");
		sfp_speed[slot] = SFP_SPEED_AUTO;
	} else {
		goto err;
	}
	sfp_pins_last |= 0x1 << (slot << 2);
	handle_sfp();
	return;
err:
	cmd_error("Usage:\n\ttsfp [<PORT> [1g|2g5|10g]]\n");
}
		} else if (cmd_compare(0, "sfp")) {
			parse_sfp();
		} else if (cmd_compare(0, "port")) {
			parse_port();
		} else if (cmd_compare(0, "mtu")) {
			parse_mtu();
		} else if (cmd_compare(0, "pvid")) {
			if (cmd_words_len == 3 && cmd_parse_port_separator(cmd_words_b[1]) != 0
			    && atoi_short(cmd_words_b[2]) && atoi_results_short <= 4094)
				port_pvid_set(atoi_results_u8, atoi_results_short);
			else {
				cmd_error("pvid <port> <0-4094>\n");
			}
		} else if (cmd_compare(0, "ingress")) {
			parse_ingress();
*/
