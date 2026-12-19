extern __xdata struct dhcp_state dhcp_state;
		} else {
	if (cmd_words_len == 1) {
		write_char('\n');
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
	if (cmd_words_len < 2) {
	uint8_t log_port = 0;
	__xdata vlan_ingress_mode_t mode = VLAN_INVALID;
	uint8_t idx = cmd_words_b[1];
		if (!cmd_is_space_or_nul(idx))
		// Setting mode for all ports at once
		for (log_port = MACHINE_MIN_PORT; log_port <= MACHINE_MAX_PORT; log_port++) {
			if (!port_ingress_filter(log_port, mode)) {
				cmd_error("cannot set the ingress filter for port "); print_phys_port(log_port); write_char('\n');
				return;
		print_string("All ports ingress filter set to: ");
		print_port_ingress_filter_mode(mode); write_char('\n');
		for(uint8_t w = 1; w < cmd_words_len; w++) {
			idx = cmd_words_b[w];
			if (ret != 1) {
				cmd_error("Invalid physical port number\n");
				continue;
			}
			log_port = atoi_results_u8;
			idx += ret;
				cmd_error("Invalid ingress mode for port "); print_phys_port(log_port); print_string(" in ingress command\n");
				goto err;
			}
			if (!port_ingress_filter(log_port, mode)) {
				cmd_error("cannot set the ingress filter for port "); print_phys_port(log_port); write_char('\n');
				return;
			print_string("Port "); print_phys_port(log_port);
			print_string(" ingress filter set to: ");
			print_port_ingress_filter_mode(mode); write_char('\n');
	cmd_error("ingress [p]<u/t/a>...\n");
		write_char('\n');
	} else {
	uint8_t p;
		for (p = MACHINE_MIN_PORT; p <= MACHINE_MAX_PORT; p++) {
			reg_read_m(RTL8373_REG_MAC_L2_PORT_MAX_LEN + ((uint16_t) p << 8));
			uint16_t mtu = SFR_DATA_U16 & 0x3fff;
			print_string("Port "); print_phys_port(p);
			write_char(' '); print_short(mtu); write_char('\n');
	if (cmd_words_len != 3)
	p = atoi_results_u8;
	print_byte(p);
	if (atoi_short(cmd_words_b[2]) == 0 || atoi_results_short < 64 || atoi_results_short > 0x3fff) {
		cmd_error("MTU must be 64..16383\n");
	REG_WRITE(RTL8373_REG_MAC_L2_PORT_MAX_LEN + ((uint16_t) p << 8), (atoi_results_short >> 10) & 0xf, (atoi_results_short >> 2) & 0xff,
		  ((atoi_results_short & 0x3) << 6) | ((atoi_results_short >> 8) & 0x3f), atoi_results_short & 0xff);
	write_char('\n');
	cmd_error("mtu [port] [size]\n");
