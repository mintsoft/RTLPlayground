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
	if (cmd_words_len < 3)
		return;

	phy_settings.port = atoi_results_u8;

	cmd_execute(2, port_cmds);
}

// port 1 show
void cmd_parse_port_NUMBER_show(void)
{
	cmd_expect_words(3);

	print_string("Name: ");
	print_string_x(port_names[phy_settings.port]);
	if (port_to_sds_usage(phy_settings.port) != SDS_SFP) {
		phy_show(phy_settings.port);
	} else {
		write_char('\n');
	}
	port_media_show(phy_settings.port);

	reg_read_m(RTL8373_REG_MAC_L2_PORT_MAX_LEN + ((uint16_t)phy_settings.port << 8));
	uint16_t mtu = SFR_DATA_U16 & 0x3fff;
	print_string("MTU: ");
	print_short(mtu);
	write_char('\n');

	print_string("PVID: ");
	print_short(port_pvid_get(phy_settings.port));
	write_char('\n');

	int8_t sds = port_to_sds(phy_settings.port);
	if (sds >= 0 && machine.sds_settings[sds].usage == SDS_SFP) {
		print_string("\nPort ");
		print_phys_port(phy_settings.port);
		if (gpio_pin_test(machine.sds_settings[sds].sds_settings_t.sfp.pin_detect)) {
			print_string(" - empty\n");
		} else if (!sfp_read_block(sds, 11, 2)) {
			print_string(" - I2C read failed on this slot\n");
		} else {
			print_string(" - Rate: "); print_byte(sfp_buf[1]);
			print_string("  Encoding: "); print_byte(sfp_buf[0]);
			write_char('\n');
			if (!sfp_print_info(sds) || !sfp_print_measurements(sds))
				print_string("Warning: I2C read failed on this slot\n");
		}
	}
	cmd_status = CMD_OK;
}

// port 1 name hello
void cmd_parse_port_NUMBER_name(void)
{
	cmd_at_least_words(3);

	uint8_t i = 0;
	if (cmd_words_len > 3) {
		while ( (i < PORT_NAME_SIZE-1) && (cmd_buffer[cmd_words_b[3] + i] != NUL) ) {
			port_names[phy_settings.port][i] = name_char(cmd_buffer[cmd_words_b[3] + i]);
			i++;
		}
	}

	port_names[phy_settings.port][i] = NUL;
	print_string("\nName set to: \"");
	print_string_x(port_names[phy_settings.port]);
	print_string("\"\n");
	cmd_status = CMD_OK;
}

// port 1 cabletest [run|show]
void cmd_parse_port_NUMBER_cabletest(void)
{
	cmd_expect_words(4);

	if (cmd_compare(3, "run")) {
		cmd_parse_port_NUMBER_cabletest_run();
	} else if (cmd_compare(3, "show")) {
		cmd_parse_port_NUMBER_cabletest_show();
	}
}

void cmd_parse_port_NUMBER_cabletest_show(void)
{
	cabletest_show();
	cmd_status = CMD_OK;
}
void cmd_parse_port_NUMBER_cabletest_run(void)
{
	cabletest_run(phy_settings.port);
	cmd_status = CMD_OK;
}

void set_phy_speed(void)
{
	if (cmd_compare(3, "10m")) {
		phy_settings.speed = PHY_SPEED_10M;
		if (cmd_words_len == 5 && cmd_compare(4, "half"))
			phy_settings.duplex = PHY_DUPLEX_HALF;
		else if (cmd_words_len == 5 && cmd_compare(4, "full"))
			phy_settings.duplex = PHY_DUPLEX_FULL;
		else return;
	} else if (cmd_compare(3, "100m")) {
		phy_settings.speed = PHY_SPEED_100M;
		if (cmd_words_len == 5 && cmd_compare(4, "half"))
			phy_settings.duplex = PHY_DUPLEX_HALF;
		else if (cmd_words_len == 5 && cmd_compare(4, "full"))
			phy_settings.duplex = PHY_DUPLEX_FULL;
		else return;
	} else {
		cmd_expect_words(4);

		if (cmd_compare(3, "10g")) {
			phy_settings.speed = PHY_SPEED_10G;
		} else if (cmd_compare(3, "5g")) {
			phy_settings.speed = PHY_SPEED_5G;
		} else if (cmd_compare(3, "2g5")) {
			phy_settings.speed = PHY_SPEED_2G5;
		} else if (cmd_compare(3, "1g")) {
			phy_settings.speed = PHY_SPEED_1G;
		} else if (cmd_compare(3, "auto")) {
			phy_settings.speed = PHY_SPEED_AUTO;
		} else {
			return;
		}
	}

	phy_set_speed();
	cmd_status = CMD_OK;
}

void set_sfp_speed(int8_t slot)
{
	cmd_expect_words(4);
	if (cmd_compare(3, "10g")) {
		sfp_speed[slot] = SFP_SPEED_10G;
	} else if (cmd_compare(3, "2g5")) {
		sfp_speed[slot] = SFP_SPEED_2G5;
	} else if (cmd_compare(3, "1g")) {
		sfp_speed[slot] = SFP_SPEED_1G;
	} else if (cmd_compare(3, "100m")) {
		sfp_speed[slot] = SFP_SPEED_100M;
	} else if (cmd_compare(3, "auto")) {
		sfp_speed[slot] = SFP_SPEED_AUTO;
	} else {
		return;
	}

	sfp_pins_last |= 0x1 << (slot << 2);
	handle_sfp();
	cmd_status = CMD_OK;
}

//port 1 speed <x> <duplex>
void cmd_parse_port_NUMBER_speed(void)
{
	cmd_expect_words_range(4,5);

	int8_t sds = port_to_sds(phy_settings.port);
	if (sds < 0 || machine.sds_settings[sds].usage != SDS_SFP) {
		set_phy_speed();
	} else {
		set_sfp_speed(sds);
	}
}

//port 1 down
void cmd_parse_port_NUMBER_down(void)
{
	cmd_expect_words(3);
	phy_settings.speed = PHY_OFF;
	phy_set_speed();
	cmd_status = CMD_OK;
}

//port 1 up
void cmd_parse_port_NUMBER_up(void)
{
	cmd_expect_words(3);
	phy_settings.speed = PHY_SPEED_AUTO;
	phy_set_speed();
	cmd_status = CMD_OK;
}

//port 1 mtu 1500
void cmd_parse_port_NUMBER_mtu(void)
{
	cmd_expect_words(4);

	if (atoi_short_word(cmd_words_b[3]) == 0 || atoi_results_short < 64 || atoi_results_short > 0x3fff)
		return;

	REG_WRITE(RTL8373_REG_MAC_L2_PORT_MAX_LEN + ((uint16_t) phy_settings.port << 8),
		(atoi_results_short >> 10) & 0xf, (atoi_results_short >> 2) & 0xff,
		((atoi_results_short & 0x3) << 6) | ((atoi_results_short >> 8) & 0x3f),
		atoi_results_short & 0xff
	);
	cmd_status = CMD_OK;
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
	cmd_expect_words(4);
	if (atoi_short_word(cmd_words_b[3]) == 0 || atoi_results_short > 4094)
		return;

	port_pvid_set(phy_settings.port, atoi_results_short);
	cmd_status = CMD_OK;
}

// port 1 untagged 3
void cmd_parse_port_NUMBER_untagged(void)
{
	cmd_expect_words(4);

	if (atoi_short_word(cmd_words_b[3]) == 0)
		return;

	if (atoi_results_short > 4094 || atoi_results_short == 0)
		return;

	vlan_port_change(atoi_results_short, phy_settings.port, 1, 0);
	cmd_status = CMD_OK;
}

// port 1 remove-tagged 4
void cmd_parse_port_NUMBER_tagged(void)
{
	cmd_expect_words(4);

	if (atoi_short_word(cmd_words_b[3]) == 0)
		return;

	if (atoi_results_short > 4094 || atoi_results_short == 0)
		return;

	vlan_port_change(atoi_results_short, phy_settings.port, 1, 1);
	cmd_status = CMD_OK;
}

// port 1 untagged 3
void cmd_parse_port_NUMBER_remove_untagged(void)
{
	cmd_expect_words(4);

	if (atoi_short_word(cmd_words_b[3]) == 0)
		return;

	if (atoi_results_short > 4094 || atoi_results_short == 0)
		return;

	vlan_port_change(atoi_results_short, phy_settings.port, 0, 0);
	cmd_status = CMD_OK;
}

// port 1 remove-tagged 4
void cmd_parse_port_NUMBER_remove_tagged(void)
{
	cmd_expect_words(4);

	if (atoi_short_word(cmd_words_b[3]) == 0)
		return;

	if (atoi_results_short > 4094 || atoi_results_short == 0)
		return;

	vlan_port_change(atoi_results_short, phy_settings.port, 0, 1);
	cmd_status = CMD_OK;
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
	cmd_expect_words(4);

	__xdata vlan_ingress_mode_t mode = VLAN_INVALID;

	if (cmd_compare(3, "untagged")) {
		mode = VLAN_UNTAGGED;
	} else if (cmd_compare(3, "tagged")) {
		mode = VLAN_TAGGED;
	} else if (cmd_compare(3, "none")) {
		mode = VLAN_ALL;
	} else
		return;

	if (!port_ingress_filter(phy_settings.port, mode))
		return;

	cmd_status = CMD_OK;
}

// port 1 pause [tx-only|tx-only|auto|off]
void cmd_parse_port_NUMBER_pause(void)
{
	cmd_expect_words(4);
	// NOT IMPLEMENTED YET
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

/*


void parse_isolate(void)
{
	uint16_t members = 0;

	if (cmd_words_len < 3)
		goto err;

	print_string("\nISOLATE ");

	if (cmd_parse_port_separator(cmd_words_b[1]) == 0)
		goto err;
	uint8_t port_configured = atoi_results_u8;

	print_byte(port_configured); write_char('\n');

	if (cmd_compare(2, "show")) {
		members = port_isolation_get(port_configured);
		for (uint8_t i = 0; i < 10; i++) {
			if (members & 1) {
				print_phys_port(i);
				write_char(' ');
			}
			members >>= 1;
		}
		return;
    }

	if (cmd_compare(2, "off")) {
		for (uint8_t i = MACHINE_MIN_PORT; i <= MACHINE_MAX_PORT; i++)
			members |= ((uint16_t)1) << i;
		members |= PMASK_CPU; // CPU-port
		port_isolate(port_configured, members);
		return;
	}

	uint8_t w = 2;
	while (w < cmd_words_len) {
		if (cmd_parse_port_cpu_separator(cmd_words_b[w++]) == 0)
			goto err;
		uint8_t port = atoi_results_u8;
		members |= ((uint16_t)1) << port;
	}

	port_isolate(port_configured, members);
	return;

err:
	cmd_error("isolate <port> [show|off] [port]...\n");
}

void parse_mirror(void)
{
	__xdata uint8_t mirroring_port = 0;
	__xdata uint16_t rx_pmask = 0;
	__xdata uint16_t tx_pmask = 0;

	if (cmd_compare(1, "status")) {
		reg_read_m(RTL837x_MIRROR_CTRL);
		uint8_t mPort = sfr_data[3];
		if (mPort & 1) {
			print_string("Enabled: ");
		} else {
			print_string("NOT Enabled: ");
		}
		print_string("Mirroring port: ");
		print_phys_port(mPort >> 1);
		reg_read_m(RTL837x_MIRROR_CONF);
		uint16_t m = sfr_data[0];
		m = (m << 8) | sfr_data[1];
		print_string(", Port mask RX: ");
		print_short(m);
		m = sfr_data[2];
		m = (m << 8) | sfr_data[3];
		print_string(", Port mask TX: ");
		print_short(m);
		write_char('\n');
		return;
	} else if (cmd_compare(1, "off")) {
		port_mirror_del();
		return;
	}

	if (cmd_words_len < 2)
		goto err;

	// The first argument is the mirroring (monitor) port
	uint8_t ret = cmd_parse_port_separator(cmd_words_b[1]);
	if (ret == 0)
		goto err;
	mirroring_port = atoi_results_u8;

	uint8_t w = 2;
	uint8_t port;
	while (w < cmd_words_len) {
		uint8_t idx = cmd_words_b[w++];
		ret = cmd_parse_port(idx);
		if (ret == 0)
			goto err;

		idx += ret;
		port = atoi_results_u8;

		ret = cmd_buffer[idx];
		if (ret == 't' || ret == 'r')
			idx++;
		if (!cmd_is_space_or_nul(idx))
			goto err;
		uint16_t pmask = ((uint16_t)1) << port;
		if (ret != 't')
			rx_pmask |= pmask;
		if (ret != 'r')
			tx_pmask |= pmask;
	}
	port_mirror_set(mirroring_port, rx_pmask, tx_pmask);
	return;

err:
	cmd_error("Port/command missing: mirror [status/off/<mirroring port> [port][t/r]]...\n");
	return;
}


void parse_eee(void)
{
	__xdata int8_t port = -1;
	__xdata uint8_t speed = EEE_2G5;
	__xdata uint8_t speed_word = 0;

	// Check if word 2 is a speed (contains 'g' or 'm') or a port number
	if (cmd_words_len >= 3) {
		uint8_t idx = cmd_words_b[2];
		// Skip digits to check if there's a letter after
		while (isnumber(cmd_buffer[idx]))
			idx++;
		if (cmd_buffer[idx] == 'g' || cmd_buffer[idx] == 'm') {
			// Word 2 is a speed (e.g., "2g5", "100m", "1g")
			speed_word = 2;
		} else if (cmd_is_space_or_nul(idx)) {
			// Word 2 is a port number
			if (cmd_parse_port_separator(cmd_words_b[2]) == 0) {
				cmd_error("Speed word invalid, use: [100m|1g|2g5]\n");
				return;
			}
			port = atoi_results_u8;
			// Check if word 3 is a speed
			if (cmd_words_len >= 4)
				speed_word = 3;
		}
	}

	if (port_to_sds_usage(port) == SDS_EPHY) {
		uint8_t sds = port_to_sds(port);
		uint8_t phy_type = machine.sds_settings[sds].sds_settings_t.ephy.type;
		switch (get_phy_max_speed(phy_type)) {
			case PHY_SPEED_10G:
				speed = EEE_10G;
				break;
			default:
				break;
		}
	}

	// Parse speed if found
	if (speed_word > 0) {
		if (cmd_compare(speed_word, "100m"))
			speed = EEE_100;
		else if (cmd_compare(speed_word, "1g"))
			speed = EEE_1000;
		else if (cmd_compare(speed_word, "2g5"))
			speed = EEE_2G5;
		else 
		{
			cmd_error("Speed word invalid, use: [100m|1g|2g5]\n");
			return;
		}
	}
	if (cmd_compare(1, "on")) {
		if (port >= 0)
			port_eee_enable(port, speed);
		else
			port_eee_enable_all(speed);
	} else if (cmd_compare(1, "off")) {
		if (port >= 0)
			port_eee_disable(port);
		else
			port_eee_disable_all();
	} else if (cmd_compare(1, "status")) {
		if (port >= 0)
			port_eee_status(port);
		else
			port_eee_status_all();
	} else {
		cmd_error("eee [on|off|status] [port] [100m|1g|2g5]\n");
	}
}


void parse_bw(void)
{
	if (cmd_words_len < 3) // Check for at least 3 arguments
		goto err;

	if (cmd_parse_port_separator(cmd_words_b[2]) == 0)
		goto err;
	uint8_t port = atoi_results_u8;

	if (cmd_compare(1, "status")) {
		bandwidth_status(port);
		return;
	}

	if (cmd_words_len < 4) // Check for at least 4 arguments
		goto err;

	// Ensure first argument is only `in` or `out`.
	__bit is_in = cmd_compare(1, "in") != 0;
	if (!(is_in || cmd_compare(1, "out")))
		goto err;

	if (cmd_compare(3, "drop")) {
		if (is_in) {
			bandwidth_ingress_drop(port);
			return;
		}
		goto err;
	}

	if (cmd_compare(3, "fc")) {
		if (is_in) {
			bandwidth_ingress_fc(port);
			return;
		}
		goto err;
	}

	if (cmd_compare(3, "off")) {
		if (is_in) {
			bandwidth_ingress_disable(port);
		} else  {
			bandwidth_egress_disable(port);
		}
		return;
	}

	__xdata uint32_t bw = 0;
	uint8_t hex_size = atoi_hex(cmd_words_b[3]);
	if (hex_size == 0 || hex_size > 4)
		goto err;

	uint8_t i = 0;
	do {
		hex_size--;
		*(((uint8_t *) &bw) + hex_size) = hexvalue[i++];
	} while (hex_size);

	if (bw < 16)
		goto err;

	if (is_in) {
		bandwidth_ingress_set(port, bw);
	} else {
		bandwidth_egress_set(port, bw);
	}
	return;

err:
	cmd_error("bw [in|out|status] <port> [<hexvalue>|off|drop|fc]\n");
}

static __code const char * __code const storm_types[STORM_TYPES] = { "bcast", "mcast", "ucast", "umcast" };

void parse_storm(void)
{
	uint8_t port, type, d;
	__xdata uint32_t rate;
	__xdata uint8_t *p;

	if (cmd_words_len == 1)
		return storm_show();
	if (cmd_words_len < 4 || !cmd_parse_port_separator(cmd_words_b[1]))
		goto err;
	port = atoi_results_u8;

	type = 0;
	while (!cmd_compare(2, storm_types[type])) {
		if (++type == STORM_TYPES)
			goto err;
	}

	if (cmd_words_len == 4 && cmd_compare(3, "off"))
		return storm_off(port, type);
	if (cmd_words_len != 5)
		goto err;

	rate = 0;
	p = &cmd_buffer[cmd_words_b[3]];
	do {
		d = *p++ - '0';
		if (d > 9 || rate > 99999999)
			goto err;
		rate = (rate << 3) + (rate << 1) + d;
	} while (*p != ' ' && *p != NUL);

	if (cmd_compare(4, "pps")) {
		if (!rate || rate > 0xfffff)
			goto err;
		storm_set(port, type, rate, 1);
	} else if (cmd_compare(4, "kbps")) {
		if (!rate || rate > 10000000)
			goto err;
		storm_set(port, type, rate, 0);
	} else {
		goto err;
	}
	return;

err:
	cmd_error("usage: storm [<port> bcast|mcast|ucast|umcast <rate> pps|kbps|off]\n");
}
		} else if (cmd_compare(0, "isolate")) {
			parse_isolate();
		} else if (cmd_compare(0, "mirror")) {
			parse_mirror();
		} else if (cmd_compare(0, "eee")) {
			parse_eee();
		} else if (cmd_compare(0, "bw")) {
			parse_bw();
		} else if (cmd_compare(0, "storm")) {
			parse_storm();
*/
