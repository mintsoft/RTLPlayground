extern __xdata struct flash_region_t flash_region;
extern __xdata uint16_t management_vlan;
{
	// return (l >= '0' && l <= '9');
	l -= '0';
	return (l <= ('9'-'0'));
}
	}
			}
		}
	}
	}
	}
			}
		}
	}
	}
// Sets the management MAC from a "mac <aa:bb:cc:dd:ee:ff>" command (or prints
// the current one with a bare "mac"). Refuses blank/multicast/all-zero-OUI
// addresses so the running MAC stays reachable, and
// re-registers the static L2 management entry so the change applies without a
// reboot. As a regular command a "mac ..." line in the startup config applies
// on every boot (execute_config runs before the final static L2 entry).
	if (cmd_words_len == 1) {
		print_string("Current MAC: ");
		print_mac(uip_ethaddr.addr);
		write_char('\n');
		return;
	if (cmd_words_len != 2 || !parse_mac(cmd_words_b[1])) {
		cmd_error("mac [<aa:bb:cc:dd:ee:ff>]\n");
		return;
	if ((mac_parse_result[0] & 0x01) || ((mac_parse_result[0] | mac_parse_result[1] | mac_parse_result[2]) == 0)) {
		cmd_error("the MAC must be unicast with a non-zero first three bytes\n");
	}
	if (memcmp(mac_parse_result, uip_ethaddr.addr, 6) == 0) {
		print_string("MAC unchanged\n");
	// Swap the static management entry over to the new address: remove the
	// old one (still in uip_ethaddr) before overwriting it.
	port_l2_static_mgmt(uip_ethaddr.addr, management_vlan, true);
	memcpy(uip_ethaddr.addr, mac_parse_result, 6);
	port_l2_static_mgmt(uip_ethaddr.addr, management_vlan, false);
	print_string("MAC set to: ");
	print_mac(uip_ethaddr.addr);
	write_char('\n');
	print_string("Save the startup config to keep it across reboots\n");
	if (cmd_compare(1, "show")) {
		return;
			return;
		}
	}
	vlan_settings.vlan = 0;
	vlan_settings.members = 0;
	vlan_settings.tagged = 0;
	if (cmd_words_len < 2)
	// Parse the VLAN number
	if (atoi_short(cmd_words_b[1]) != 0) {
		if (atoi_results_short > 4094)
			goto err;
		vlan_settings.vlan = atoi_results_short;
		if (cmd_compare(2, "mgmt")) {
			if (management_vlan == vlan_settings.vlan) {
				print_string("Management VLAN unchanged\n");
			}
			port_l2_static_mgmt(uip_ethaddr.addr, management_vlan, true);
			management_vlan = vlan_settings.vlan;
			port_l2_static_mgmt(uip_ethaddr.addr, management_vlan, false);
			if (dhcp_state.state != DHCP_OFF)
				dhcp_start();
			if (!vlan_settings.vlan) {
				print_string("Management VLAN disabled\n");
			} else {
				print_string("Management VLAN set to "); print_short(management_vlan); write_char('\n');
		// Other commands vlan 0 is invalid
		if (!vlan_settings.vlan)
			goto err;
		if (cmd_words_len == 3 && cmd_compare(2, "d")) {
			vlan_delete(vlan_settings.vlan);
		uint8_t w = 2;
		uint8_t pos = cmd_words_b[w];
		if (cmd_words_len > w && isletter(cmd_buffer[pos])) {
			uint8_t i = 0;
			while (!cmd_is_space_or_nul(pos + i))
				i++;
			if (vlan_ptr + i > (VLAN_NAMES_SIZE - 5)) {
				print_string("VLAN name table full, name ignored\n");
			} else {
				vlan_name_remove(vlan_settings.vlan);
				__xdata uint8_t *vlan_str = &vlan_names[vlan_ptr];
				*vlan_str++ = hex[(vlan_settings.vlan >> 8) & 0xf];
				*vlan_str++ = hex[(vlan_settings.vlan >> 4) & 0xf] ;
				*vlan_str++ = hex[vlan_settings.vlan & 0xf];
				while(!cmd_is_space_or_nul(pos)) {
					uint8_t c = name_char(cmd_buffer[pos++]);
					write_char(c);
					*vlan_str++ = c;
				}
				*vlan_str++ = ' '; *vlan_str = NUL;
				vlan_ptr = vlan_str - vlan_names;
				print_string("<\n");
			}
			w++;
		uint8_t ret;
		uint8_t idx;
		while (cmd_words_len > w) {
			idx = cmd_words_b[w++];
			if (ret == 0)
				goto err;
			idx += ret;
			uint16_t pmask = ((uint16_t)1) << atoi_results_u8;
			vlan_settings.members |= pmask;
			if (cmd_buffer[idx] == 't') {
				vlan_settings.tagged |= pmask;
				idx++;
			}
			if (!cmd_is_space_or_nul(idx))
				goto err;
		vlan_create();
	if (cmd_words_len >= 3 && isletter(cmd_buffer[cmd_words_b[2]])) {
		print_string("vlan_ptr "); print_short(vlan_ptr); write_char(':');
		write_char('>'); print_string_x(&vlan_names[0]); write_char('<'); write_char('\n');
	cmd_error("vlan (<vlan-id>|show) [port][t]...\n");
		} else {
