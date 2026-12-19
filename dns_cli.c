		if (dns_state.status == DNS_PENDING) {
			print_string("DNS: a lookup is already running\n");
		for (n = 0; s[n] && s[n] != ' '; n++) {
			if (n == DNS_NAME_LEN - 1)
			dns_state.name[n] = s[n];
		dns_state.name[n] = 0;
		dns_state.verbose = 1;
		dns_lookup();
		if (dns_state.status == DNS_DONE) {
			print_ip(dns_state.addr);
		return;
