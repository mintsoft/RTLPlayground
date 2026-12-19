#pragma codeseg BANK2
#pragma constseg BANK2
extern __code const struct machine machine;
extern __xdata bool lldp_enabled;
extern __xdata char passwd[21];
extern __xdata uint16_t session_timeout;
{
	// return (l >= 'a' && l <= 'z') || (l >= 'A' && l <= 'Z');
	// Make it lowercase
	l |= 0x20;
	l -= 'a';
	return (l <= ('z'-'a'));
}
{
}
{
	}
}
{
			break;
			break;
		}
		}
	}
	}
}
{
	}
}
{
				break;
		}
	}
}
{
	}
}
{
	}
}
{
			goto err;
			}
		}
err:
}
{
}
{
}
{
	__xdata uint8_t group;
	__xdata uint16_t members = 0;
	if (cmd_compare(1, "show")) {
		print_string("LAG status:\n");
		for (uint8_t i = 0; i < 4; i++) {
			write_char(' '); write_char('1' + i);
			members = port_lag_members_get(i);
			if (!members) {
				print_string(" disabled\n");
				continue;
			}
			print_string(" member ports: ");
			for (uint8_t j = 0; j < 10; j++) {
				if (members & 1) {
					print_phys_port(j);
					write_char(' ');
				}
				members >>= 1;
			}
			reg_read_m(RTL837X_TRK_HASH_CTRL_BASE + (i << 2));
			print_byte(sfr_data[3]);
			print_string(")\n");
		}
		return;
	}
	if (cmd_words_len < 3)
		goto err;
	// Parse group, expect only one number 0-9;
	if (atoi_byte(cmd_words_b[1]) != 1)
		goto err;
	group = atoi_results_u8 - 1;
	if (group > 3)
		goto err;
	if (cmd_compare(2, "d")) {
		lacp_lag_set(group, 0);
		port_lag_members_set(group, 0);
		return;
	}
	uint8_t w = 2;
	__xdata uint8_t lacp_mode = 0;
	if (cmd_words_len > 2 && cmd_compare(2, "lacp")) {
		lacp_mode = 1;
		w = 3;
		if (cmd_words_len > 3 && cmd_compare(3, "off")) {
			lacp_lag_set(group, 0);
			return;
		}
	}
	while (w < cmd_words_len) {
		// Parse port.
			goto err;
		members |= ((uint16_t)1) << atoi_results_u8;
	}
	if (lacp_mode) {
		lacp_lag_set(group, members);
	} else {
		lacp_lag_set(group, 0);
		port_lag_members_set(group, members);
	}
	return;
err:
	cmd_error("lag (show | <1-4> (d | [lacp] <port>...))\n");
}
{
	// Parse group, expect only one number 0-9.
	if (cmd_words_len < 3 || atoi_byte(cmd_words_b[1]) != 1)
		goto err;
	uint8_t group = atoi_results_u8 - 1;
	if (group > 3)
		goto err;
	uint8_t hash = 0;
	uint8_t w = 2;
	while (w < cmd_words_len) {
		if (cmd_compare(w, "spa"))
			hash |= LAG_HASH_SOURCE_PORT_NUMBER;
		else if (cmd_compare(w, "smac"))
			hash |= LAG_HASH_L2_SMAC;
		else if (cmd_compare(w, "dmac"))
			hash |= LAG_HASH_L2_DMAC;
		else if (cmd_compare(w, "sip"))
			hash |= LAG_HASH_L3_SIP;
		else if (cmd_compare(w, "dip"))
			hash |= LAG_HASH_L3_DIP;
		else if (cmd_compare(w, "sport"))
			hash |= LAG_HASH_L4_SPORT;
		else if (cmd_compare(w, "dport"))
			hash |= LAG_HASH_L4_DPORT;
		else {
			print_string("Error: invalid hash type:");
			print_string_x(&cmd_buffer[cmd_words_b[w]]);
			write_char('\n');
			goto err;
		}
		w++;
	}
	port_lag_hash_set(group, hash);
	return;
err:
	cmd_error("laghash <1-4> [smac|dmac|sip|dip|sport|dport]\n");
}
{
	}
	}
		return;
		return;
	}
}
{
		}
		return;
	}
		goto err;
		goto err;
	}
	return;
err:
	return;
}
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
		cmd_error("Invalid port number\n");
		return;
	}
	phy_settings.port = atoi_results_u8;
	print_string("Logical Port: "); print_byte(phy_settings.port); write_char('\n');
	phy_settings.duplex = PHY_DUPLEX_BOTH;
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
{
	}
}
{
}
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
}
{
		goto err;
				return;
			}
			return;
		}
			return;
		}
		}
		}
	} else {
		goto err;
	}
	}
	return;
err:
}
{
	if (cmd_words_len >= 1) {
		} else if (cmd_compare(0, "port")) {
		} else if (cmd_compare(0, "mtu")) {
		} else if (cmd_compare(0, "ip")) {
		} else if (cmd_compare(0, "gw")) {
		} else if (cmd_compare(0, "netmask")) {
		} else if (cmd_compare(0, "igmp")) {
		} else if (cmd_compare(0, "mac")) {
		} else if (cmd_compare(0, "hostname")) {
		} else if (cmd_compare(0, "stp")) {
		} else if (cmd_compare(0, "lacp")) {
		} else if (cmd_compare(0, "pvid")) {
		} else if (cmd_compare(0, "vlan")) {
		} else if (cmd_compare(0, "lag")) {
		} else if (cmd_compare(0, "laghash")) {
		} else if (cmd_compare(0, "passwd")) {
		} else if (cmd_compare(0, "eee")) {
		} else if (cmd_compare(0, "ingress")) {
		} else if (cmd_compare(0, "session")) {
			cmd_error("Unknown command\n");
		}
	}
}
