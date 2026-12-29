#include "cmd_parse_2_system.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __xdata struct syslog_state syslog_state;
extern __xdata struct dhcp_state dhcp_state;
extern __code const struct machine machine;
extern __xdata struct ntp_state ntp_state;
extern __xdata uint16_t session_timeout;
extern __xdata uint16_t management_vlan;
extern __xdata char passwd[21];

// system dns server
// system dns show
void cmd_parse_system_dns(void)
{
}
// system dns server 1.2.3.4 [5.6.7.8]
void cmd_parse_system_dns_server(void)
{
}


// system dst [off|eu|us]
void cmd_parse_system_dst(void)
{
}

// system factory-reset
void cmd_parse_system_factory_reset(void)
{
}

// system hostname set <name>
// system hostname show
void cmd_parse_system_hostname(void)
{
}

// system hostname set blah
void cmd_parse_system_hostname_set(void)
{
}

void cmd_parse_system_hostname_show(void)
{
}

// system ip show
void cmd_parse_system_ip_show(void)
{
}

// system ip
void cmd_parse_system_ip(void)
{
}

// system ip static 10.10.10.10/24
void cmd_parse_system_ip_static(void)
{
}

// system ip gateway <ip>
void cmd_parse_system_ip_gateway(void)
{
}

// system mac set xxx
// system mac show
void cmd_parse_system_mac(void)
{
}

void cmd_parse_system_mac_show(void)
{
}
void cmd_parse_system_mac_set(void)
{
}


// system mac-table [show|clear]
void cmd_parse_system_mac_table(void)
{
}

// system mgmt-vlan show
void cmd_parse_system_mgmt_vlan_show(void)
{
}

// system mgmt-vlan set x
void cmd_parse_system_mgmt_vlan_set(void)
{
}

// system mgmt-vlan [set|show]
void cmd_parse_system_mgmt_vlan(void)
{
}

// system ntp show
void cmd_parse_system_ntp_show(void)
{
}

// system ntp
void cmd_parse_system_ntp(void)
{
}

void cmd_parse_system_ntp_interval(void)
{
}

void cmd_parse_system_ntp_timezone(void)
{
}
// system ntp server blah
void cmd_parse_system_ntp_server(void)
{
}


// system password
void cmd_parse_system_password(void)
{
}

// system reboot
void cmd_parse_system_reboot(void)
{
}

// system session-timeout blah
void cmd_parse_system_session_timeout(void)
{
}

// system syslog [server|port|on|off|show]
void cmd_parse_system_syslog(void)
{
}

void cmd_parse_system_syslog_server(void)
{
}

// system syslog port blah
void cmd_parse_system_syslog_port(void)
{
}

// system syslog show
void cmd_parse_system_syslog_show(void)
{
}

// system version
void cmd_parse_system_version(void)
{
}

void print_sw_version(void) __banked {
}

/*


// Sets the management MAC from a "mac <aa:bb:cc:dd:ee:ff>" command (or prints
// the current one with a bare "mac"). Refuses blank/multicast/all-zero-OUI
// addresses so the running MAC stays reachable, and
// re-registers the static L2 management entry so the change applies without a
// reboot. As a regular command a "mac ..." line in the startup config applies
// on every boot (execute_config runs before the final static L2 entry).
void parse_mac_cmd(void)
{
	if (cmd_words_len == 1) {
		print_string("Current MAC: ");
		print_mac(uip_ethaddr.addr);
		write_char('\n');
		return;
	}
	if (cmd_words_len != 2 || !parse_mac(cmd_words_b[1])) {
		cmd_error("mac [<aa:bb:cc:dd:ee:ff>]\n");
		return;
	}
	if ((mac_parse_result[0] & 0x01) || ((mac_parse_result[0] | mac_parse_result[1] | mac_parse_result[2]) == 0)) {
		cmd_error("the MAC must be unicast with a non-zero first three bytes\n");
		return;
	}
	if (memcmp(mac_parse_result, uip_ethaddr.addr, 6) == 0) {
		print_string("MAC unchanged\n");
		return;
	}

	// Swap the static management entry over to the new address: remove the
	// old one (still in uip_ethaddr) before overwriting it.
	port_l2_static_mgmt(uip_ethaddr.addr, management_vlan, true);
	memcpy(uip_ethaddr.addr, mac_parse_result, 6);
	port_l2_static_mgmt(uip_ethaddr.addr, management_vlan, false);

	print_string("MAC set to: ");
	print_mac(uip_ethaddr.addr);
	write_char('\n');
	print_string("Save the startup config to keep it across reboots\n");
}


void parse_passwd(void)
{
	// cmd_words_len can be more then 2 if a SPACE in the password.
	if (cmd_words_len >= 2) {
		uint8_t i = cmd_words_b[1];		
		uint8_t c = 0;
		uint8_t j = 0;
		do {
			c = cmd_buffer[i++];
			passwd[j++] = c;
		} while (c != NUL && j < 20);
		passwd[j] = NUL;
		/* Logins made with the old password end here. With one session the next
		 * login pushed a leftover one out; with several it would stay valid. */
		session_init();
		return;
	}
	cmd_error("Missing password\n");
}

void parse_syslog(void)
{
	if (cmd_words_len < 2) // no argument -> print status
	{
		print_string("Current syslog status: ");
		if (syslog_state.enabled) {
			print_string("enabled, sending to ");
			print_ip(syslog_state.server_ip);
			write_char(':'); itoa_short(syslog_state.server_port);
			write_char('\n');
		} else {
			print_string("disabled\n");
		}
		return;
	}

	if (cmd_compare(1, "on")) {
		syslog_start();
	} else if (cmd_compare(1, "off")){
		syslog_stop();
	} else if (cmd_compare(1, "ip")) {
		if (cmd_words_len < 3) { // no additional arguemnt -> print current ip
			print_string("Current syslog IP: ");
			print_ip(syslog_state.server_ip);
			return;
		} else if (parse_ip(cmd_words_b[2]) != 0) {
			uint8_t was_enabled = syslog_state.enabled;
			if (was_enabled)
				syslog_stop();
			print_string("Setting new syslog IP.\n");
			syslog_state.server_ip[0] = ip[0]; syslog_state.server_ip[1] = ip[1];
			syslog_state.server_ip[2] = ip[2]; syslog_state.server_ip[3] = ip[3];
			if (was_enabled)
				syslog_start();
		} else {
			cmd_error("Invalid IP address\n");
		}
	} else if (cmd_compare(1, "port")) {
		if (cmd_words_len < 3) { // no additional argument -> print current port
			print_string("Current syslog port: ");
			itoa_short(syslog_state.server_port); write_char('\n');
			return;
		}
		/* atoi_short() returns zero for no digits and for a value past
		 * 65535; port zero is not a port either, so both tests are needed. */
		if (!atoi_short(cmd_words_b[2]) || !atoi_results_short) {
			cmd_error("Invalid port\n");
			return;
		}
		/* The port is frozen into the connection by uip_udp_new(), so
		 * changing it has to tear the connection down and build a new one -
		 * same dance as setting the address above. */
		syslog_port_was_on = syslog_state.enabled;
		if (syslog_port_was_on)
			syslog_stop();
		print_string("Setting new syslog port.\n");
		syslog_state.server_port = atoi_results_short;
		if (syslog_port_was_on)
			syslog_start();
	}
	else
	{
		cmd_error("syslog [on|off|ip [ip-address]|port [number]]\n"
			  "  on/off enables or disables syslog, ip sets the syslog server IP address,\n"
			  "  port sets the destination UDP port (default 514)\n");
	}
}

void parse_session(void)
{
	if (cmd_words_len >= 2) {
		/* atoi_short() returns zero for no digits and for a value past
		 * 65535; a zero-second timeout is not useful either, so both
		 * tests are needed. */
		if (!atoi_short(cmd_words_b[1]) || !atoi_results_short) {
			cmd_error("Must be 1-65535 s\n");
			return;
		}
		session_timeout = atoi_results_short;
	}
	/* Also the confirmation after setting: one message for both. */
	print_string("Session timeout: ");
	itoa_short(session_timeout);
	print_string(" s\n");
}

// Show software version
void print_sw_version(void) __banked {
	print_string("Software version: " VERSION_SW);
	print_string("\nBuild date: " BUILD_DATE);
	print_string("\nCompiler: SDCC " STR(__SDCC_VERSION_MAJOR) "." STR(__SDCC_VERSION_MINOR) "." STR(__SDCC_VERSION_PATCH) " #" STR(__SDCC_REVISION));
	print_string("\nToolchain: " SDCC_TOOLCHAIN);
	print_string("\nHardware: ");
	print_string(machine.machine_name);
	write_char('\n');
}
		if (cmd_compare(0, "reset")) {
			print_string("\nRESET\n\n");
			reset_chip();
		} else if (cmd_compare(0, "factory-reset")) {
			print_string("\nFACTORY RESET\n\n");
			flash_default_config();
			reset_chip();
		} else if (cmd_compare(0, "syslog")) {
			parse_syslog();
		} else if (cmd_compare(0, "ntp") || cmd_compare(0, "time")) {
			ntp_parse();
		} else if (cmd_compare(0, "ip")) {
			if (cmd_compare(1, "dhcp")) {
				dhcp_start();
			} else if (cmd_words_len == 1) {
				print_string("Current IP: ");
				print_ip(uip_hostaddr);
				if (dhcp_state.state == DHCP_LEASING) {
					print_string(" (dhcp, renewal in sec: ");
					print_short(dhcp_state.dhcp_timer);
					write_char(')');
				} else {
					print_string(" (static)");
				}
				write_char('\n');
			} else {
				if (parse_ip(cmd_words_b[1]) != 0) {
					if (dhcp_state.state)
						dhcp_stop();
					uip_ipaddr(&uip_hostaddr, ip[0], ip[1], ip[2], ip[3]);
					print_string("Setting ip: ");
					print_ip(ip); write_char('\n');
				} else {
					cmd_error("Invalid IP address\n" \
								 "Error: ip [<ip-address>|dhcp]\n" \
								 "  The dhcp option enables the dhcp client, calling ip without options prints the current IP\n" \
								 "  Calling with a valid IP address will stop any ongoing dhcp client and set the IP address\n");
				}
			}
		} else if (cmd_compare(0, "gw")) {
			if (cmd_words_len == 1) {
				print_string("Current gw: ");
				print_ip(uip_draddr); write_char('\n');
			} else {
				if (parse_ip(cmd_words_b[1]) != 0) {
					uip_ipaddr(&uip_draddr, ip[0], ip[1], ip[2], ip[3]);
					print_string("Setting gw: ");
					print_ip(ip); write_char('\n');
				} else {
					cmd_error("Invalid IP address\n" \
								 "Error: gw <ip-address>\n");
				}
			}
		} else if (cmd_compare(0, "netmask")) {
			if (cmd_words_len == 1) {
				print_string("Current netmask: ");
				print_ip(uip_netmask); write_char('\n');
			} else {
				if (parse_ip(cmd_words_b[1]) != 0) {
					uip_ipaddr(&uip_netmask, ip[0], ip[1], ip[2], ip[3]);
					print_string("Setting netmask: ");
					print_ip(ip); write_char('\n');
				} else {
					cmd_error("Invalid IP address\n");
				}
			}
			write_char('\n');
		} else if (cmd_compare(0, "l2")) {
			if (cmd_compare(1, "forget"))
				port_l2_forget();
			else
				port_l2_learned();
		} else if (cmd_compare(0, "mac")) {
			parse_mac_cmd();
		} else if (cmd_compare(0, "hostname")) {
			/* "hostname" alone reports the current name; "hostname <text>"
			 * sets it, sanitized to JSON-safe printable ASCII. A name with
			 * spaces would tokenize into several words - reject it instead
			 * of silently keeping the first one. */
			if (cmd_words_len == 1) {
				print_string_x(hostname);
				write_char('\n');
			} else if (cmd_words_len == 2) {
				__xdata uint8_t *hp = &cmd_buffer[cmd_words_b[1]];
				__xdata char *dst = hostname;
				for (uint8_t hn = 0; hn < sizeof(hostname) - 1; hn++) {
					uint8_t c = *hp++;
					if (c == NUL || c == '\r' || c == '\n')
						break;
					*dst++ = name_char(c);
				}
				*dst = NUL;
			} else {
				cmd_error("hostname [name] - the name must not contain spaces\n");
			}
		} else if (cmd_compare(0, "passwd")) {
			parse_passwd();
		} else if (cmd_compare(0, "version")) {
			print_sw_version();
		} else if (cmd_compare(0, "session")) {
			parse_session();


static uint8_t ntp_cli_server(void) __reentrant
{
	__xdata uint8_t *s = &cmd_buffer[cmd_words_b[2]];
	uint8_t n;

	for (n = 0; s[n] && s[n] != ' '; n++)
		if (n == DNS_NAME_LEN - 1)
			return 0;
	memcpy(ntp_state.server, s, n);
	ntp_state.server[n] = 0;
	return n;
}


static uint8_t ntp_cli_timezone(void) __reentrant
{
	__xdata uint8_t *s = &cmd_buffer[cmd_words_b[2]];
	uint8_t neg = 0, h = 0, m = 0, n = 0;
	uint16_t v;

	if (*s == '+' || *s == '-')
		neg = *s++ == '-';
	while (*s >= '0' && *s <= '9') {
		h = h * 10 + (*s++ - '0');
		if (++n > 2)
			return 0;
	}
	if (!n)
		return 0;
	if (*s == ':') {
		s++;
		if (s[0] < '0' || s[0] > '9' || s[1] < '0' || s[1] > '9')
			return 0;
		m = (s[0] - '0') * 10 + s[1] - '0';
		s += 2;
	}
	if ((*s && *s != ' ') || (m && m != 30 && m != 45))
		return 0;
	v = (uint16_t)h * 60 + m;
	if (v > (neg ? 720 : 840))
		return 0;
	ntp_state.offset = neg ? -(int16_t)v : (int16_t)v;
	return 1;
}


void ntp_parse(void) __banked __reentrant
{
	if (cmd_compare(0, "time")) {
		ntp_show_time();
		return;
	}
	if (cmd_words_len < 2) {
		ntp_show();
		return;
	}
	if (cmd_compare(1, "on")) {
		ntp_start();
		return;
	}
	if (cmd_compare(1, "off")) {
		ntp_stop();
		return;
	}
	if (cmd_words_len < 3)
		goto err;
	if (cmd_compare(1, "server")) {
		if (!ntp_cli_server())
			goto err;
		if (ntp_state.enabled)
			ntp_start();
		return;
	}
	if (cmd_compare(1, "interval")) {
		if (!atoi_short(cmd_words_b[2]) || !atoi_results_short || atoi_results_short > 1440)
			goto err;
		ntp_state.interval = atoi_results_short;
		return;
	}
	if (cmd_compare(1, "timezone")) {
		if (!ntp_cli_timezone())
			goto err;
		return;
	}
	if (cmd_compare(1, "dst")) {
		if (cmd_compare(2, "off"))
			ntp_state.dst = NTP_DST_OFF;
		else if (cmd_compare(2, "eu"))
			ntp_state.dst = NTP_DST_EU;
		else if (cmd_compare(2, "us"))
			ntp_state.dst = NTP_DST_US;
		else
			goto err;
		return;
	}
err:
	err_status = ERR_INVALID_ARGUMENT;
	print_string("Error: ntp [on|off|server <name>|interval <1-1440>|timezone <+hh:mm>|dst off|eu|us]\n");
}
	if (cmd_words_len < 2) {
		dns_show();
		return;
	}
	if (cmd_compare(1, "server") && cmd_words_len >= 3 && parse_ip(cmd_words_b[2])) {
		memcpy(dns_state.server[0], ip, 4);
		memset(dns_state.server[1], 0, 4);
		if (cmd_words_len >= 4) {
			if (!parse_ip(cmd_words_b[3]))
				goto err;
			memcpy(dns_state.server[1], ip, 4);
		}
		return;
	}
*/