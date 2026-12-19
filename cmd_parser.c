extern __code const uint8_t * __code const hex;
	if (cmd_words_len == 1) {
	} else {
		} else {
		}
	write_char('\n');
	// cmd_words_len can be more then 2 if a SPACE in the password.
	if (cmd_words_len >= 2) {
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
	cmd_error("Missing password\n");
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
				cmd_error("Speed word invalid, use: [100m|1g|2g5]\n");
				return;
			port = atoi_results_u8;
			// Check if word 3 is a speed
			if (cmd_words_len >= 4)
				speed_word = 3;
	if (port_to_sds_usage(port) == SDS_EPHY) {
		uint8_t sds = port_to_sds(port);
		uint8_t phy_type = machine.sds_settings[sds].sds_settings_t.ephy.type;
		switch (get_phy_max_speed(phy_type)) {
	// Parse speed if found
	if (speed_word > 0) {
		if (cmd_compare(speed_word, "100m"))
			speed = EEE_100;
		else if (cmd_compare(speed_word, "1g"))
			speed = EEE_1000;
		else if (cmd_compare(speed_word, "2g5"))
			speed = EEE_2G5;
		{
			cmd_error("Speed word invalid, use: [100m|1g|2g5]\n");
			return;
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
	} else {
		goto err;
	} else {
	return;
		} else {
		}
		} else {
		}
	else
	if (cmd_words_len >= 2) {
		/* atoi_short() returns zero for no digits and for a value past
		 * 65535; a zero-second timeout is not useful either, so both
		 * tests are needed. */
		if (!atoi_short(cmd_words_b[1]) || !atoi_results_short) {
			cmd_error("Must be 1-65535 s\n");
		session_timeout = atoi_results_short;
	/* Also the confirmation after setting: one message for both. */
	print_string("Session timeout: ");
	itoa_short(session_timeout);
	print_string(" s\n");
