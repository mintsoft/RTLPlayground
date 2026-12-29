#pragma codeseg BANK2
#pragma constseg BANK2
__xdata uint32_t stp_cli_cost;
__xdata uint8_t  stp_cli_val;
{
	uint8_t port;
	if (cmd_compare(1, "on")) {
		print_string("STP enabled\n");
		stp_enabled = 1;
		stp_setup();
		return;
	}
	if (cmd_compare(1, "off")) {
		print_string("STP disabled\n");
		stp_off();
		stp_enabled = 0;
		return;
	}
	if (cmd_compare(1, "status")) {
		stp_status();
		return;
	}
	if (cmd_compare(1, "clear")) {
		stp_counters_clear();
		return;
	}
	if (cmd_words_len < 3)
		goto err;
	if (cmd_compare(1, "port") || cmd_compare(1, "lag")) {
		if (cmd_words_len < 4)
			goto err;
		stp_lag_map();
		if (cmd_compare(1, "lag")) {
				goto err;
			port = STP_LAG_BASE - 1 + atoi_results_u8;
		} else {
				goto err;
			port = atoi_results_u8;
			if (stp_ent_of[port] != port) {
				print_string("Error: the port is in lag ");
				write_char('1' + stp_ent_of[port] - STP_LAG_BASE);
				write_char('\n');
				return;
			}
		}
		if (cmd_words_len < 5 && !cmd_compare(3, "on") && !cmd_compare(3, "off")
		    && !cmd_compare(3, "mcheck"))
			goto err;
		if (cmd_compare(3, "on")) {
			stp_pflags[port] |= STP_PF_ENABLED;
			stp_pflags[port] &= ~STP_PF_TRIPPED;
			if (stp_enabled) {	/* (re)join: listen first */
				stp_port_admin(port);
			}
		} else if (cmd_compare(3, "mcheck")) {
			if (stp_enabled)
				stp_port_mcheck(port);
		} else if (cmd_compare(3, "off")) {
			stp_pflags[port] &= ~STP_PF_ENABLED;
			if (stp_enabled)
				stp_port_admin(port);	/* plain forwarding */
		} else if (cmd_compare(3, "edge")) {
			/* Also drop the *operational* edge flag: it is what exempts the
			 * port from topology changes and lets it skip the listen period,
			 * so leaving it set would keep the old behaviour until the next
			 * "stp off"/"stp on". An admin edge is operational immediately. */
			if (!cmd_compare(4, "on") && !cmd_compare(4, "auto") && !cmd_compare(4, "off"))
				goto err;
			stp_pflags[port] &= ~(STP_PF_ADMEDGE | STP_PF_AUTOEDGE | STP_PF_OPEREDGE);
			if (cmd_compare(4, "on"))
				stp_pflags[port] |= STP_PF_ADMEDGE | STP_PF_OPEREDGE;
			else if (cmd_compare(4, "auto"))
				stp_pflags[port] |= STP_PF_AUTOEDGE;
		} else if (cmd_compare(3, "cost")) {
			/* raw 802.1D value, 0..200000000; 0 = auto (speed-based) */
			stp_cli_cost = 0;
			{
			__xdata uint8_t *cp = &cmd_buffer[cmd_words_b[4]];
			uint8_t digits = 0;
			if (*cp < '0' || *cp > '9')
				goto err;
			while (*cp >= '0' && *cp <= '9') {
				if (++digits > 9)
					goto err;
				stp_cli_cost = stp_cli_cost * 10 + (*cp - '0');
				cp++;
			}
			}
			if (stp_cli_cost > 200000000UL)
				goto err;
			stp_pcost[port] = stp_cli_cost;
		} else if (cmd_compare(3, "p2p")) {
			if (cmd_compare(4, "auto"))
				stp_pp2p[port] = 0;
			else if (cmd_compare(4, "on"))
				stp_pp2p[port] = 1;
			else if (cmd_compare(4, "off"))
				stp_pp2p[port] = 2;
			else
				goto err;
				goto err;
			if (atoi_results_u8 > 240 || (atoi_results_u8 & 0x0f))
				goto err;
			stp_pprio[port] = atoi_results_u8;
		} else if (cmd_compare(3, "guard")) {
			if (!cmd_compare(4, "bpdu") && !cmd_compare(4, "root") && !cmd_compare(4, "none"))
				goto err;
			stp_pflags[port] &= ~(STP_PF_BPDUGUARD | STP_PF_ROOTGUARD);
			if (cmd_compare(4, "bpdu"))
				stp_pflags[port] |= STP_PF_BPDUGUARD;
			else if (cmd_compare(4, "root"))
				stp_pflags[port] |= STP_PF_ROOTGUARD;
			if (stp_pflags[port] & STP_PF_TRIPPED) {
				stp_pflags[port] &= ~STP_PF_TRIPPED;
				stp_port_admin(port);
			}
		} else if (cmd_compare(3, "filter")) {
			if (cmd_compare(4, "on"))
				stp_pflags[port] |= STP_PF_FILTER;
			else if (cmd_compare(4, "off"))
				stp_pflags[port] &= ~STP_PF_FILTER;
			else
				goto err;
		} else {
			goto err;
		}
		return;
	}
		if (cmd_compare(1, "version")) {
			if (cmd_compare(2, "rstp"))
				stp_rstp = 1;
			else if (cmd_compare(2, "stp"))
				stp_rstp = 0;
			else
				goto err;
			return;
		}
		if (cmd_compare(1, "pathcost")) {
			if (cmd_compare(2, "long"))
				stp_pcost_short = 0;
			else if (cmd_compare(2, "short"))
				stp_pcost_short = 1;
			else
				goto err;
			return;
		}
		if (cmd_compare(1, "bpdu")) {
			if (cmd_compare(2, "filter"))
				stp_bpdu_filter = 1;
			else if (cmd_compare(2, "flood"))
				stp_bpdu_filter = 0;
			else
				goto err;
			if (!stp_enabled)
				stp_off();
			return;
		}
		goto err;
	}
	stp_cli_val = atoi_results_u8;
		if (stp_cli_val > 15)
			goto err;
		stp_prio = stp_cli_val << 4;	/* n * 4096, as the BPDU's high byte */
		stp_prio_apply();
		if (stp_cli_val < 1 || stp_cli_val > 10)
			goto err;
		if (save_cmd && !TIMES_OK(stp_cli_val, stp_maxage_s, stp_fwddelay_s))
			goto times;
		stp_hello_s = stp_cli_val;
		if (stp_cli_val < 6 || stp_cli_val > 40)
			goto err;
		if (save_cmd && !TIMES_OK(stp_hello_s, stp_cli_val, stp_fwddelay_s))
			goto times;
		stp_maxage_s = stp_cli_val;
		if (stp_cli_val < 4 || stp_cli_val > 30)
			goto err;
		if (save_cmd && !TIMES_OK(stp_hello_s, stp_maxage_s, stp_cli_val))
			goto times;
		stp_fwddelay_s = stp_cli_val;
		if (stp_cli_val < 1 || stp_cli_val > 10)
			goto err;
		stp_txhold = stp_cli_val;
	} else {
		goto err;
	}
	return;
times:
	return;
err:
}
