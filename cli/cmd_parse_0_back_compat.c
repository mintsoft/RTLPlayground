#include "cmd_parse_0_back_compat.h"

#include "cmd_parse_stp.h"
#include "cmd_parse_util.h"
#include "cmd_parse_2_port.h"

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

extern __xdata uint8_t vlan_names[VLAN_NAMES_SIZE];
extern __xdata char port_names[9][PORT_NAME_SIZE];

extern __xdata uint16_t vlan_ptr;

static inline uint8_t isnumber(uint8_t l)
{
}

static inline uint8_t isletter(uint8_t l)
{
}

void cmd_parse_netmask__(void)
{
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
}

void cmd_parse_passwd__(void)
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


void cmd_parse_eee__(void)
{
}

void cmd_parse_gw__(void)
{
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
}

void cmd_parse_hostname__(void)
{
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
}

void cmd_parse_igmp__(void)
{
}

bool vlan_ingress_mode_parse__(char c, __xdata vlan_ingress_mode_t *mode)
{
}


void cmd_parse_ingress__(void)
{
}

void cmd_parse_ip__(void)
{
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
}

void cmd_parse_lacp__(void)
{
}

void cmd_parse_lag__(void)
{
}

void cmd_parse_laghash__(void)
{
}

// Sets the management MAC from a "mac <aa:bb:cc:dd:ee:ff>" command (or prints
// the current one with a bare "mac"). Refuses blank/multicast/all-zero-OUI
// addresses so the running MAC stays reachable, and
// re-registers the static L2 management entry so the change applies without a
// reboot. As a regular command a "mac ..." line in the startup config applies
// on every boot (execute_config runs before the final static L2 entry).
void cmd_parse_mac__(void)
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

void cmd_parse_mtu__(void)
{
}

void cmd_parse_port__(void)
{
}

void cmd_parse_pvid__(void)
{
}

void cmd_parse_session__(void)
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

void cmd_parse_sfp__(void)
{
}

void cmd_parse_vlan__(void)
{
}

//remove these
void back_compat_handlers(void)
{
}