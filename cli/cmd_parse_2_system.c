	uint8_t n;
	for (n = 0; s[n] && s[n] != ' '; n++)
		if (n == DNS_NAME_LEN - 1)
	memcpy(ntp_state.server, s, n);
	ntp_state.server[n] = 0;
