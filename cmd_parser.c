extern __xdata bool lldp_enabled;
	phy_settings.port = atoi_results_u8;
			port_names[phy_settings.port][i] = name_char(cmd_buffer[cmd_words_b[3] + i]);
		phy_settings.speed = PHY_SPEED_10M;
			phy_settings.duplex = PHY_DUPLEX_HALF;
			phy_settings.duplex = PHY_DUPLEX_FULL;
		phy_settings.speed = PHY_SPEED_100M;
			phy_settings.duplex = PHY_DUPLEX_HALF;
			phy_settings.duplex = PHY_DUPLEX_FULL;
		sfp_speed[slot] = SFP_SPEED_10G;
		sfp_speed[slot] = SFP_SPEED_2G5;
		sfp_speed[slot] = SFP_SPEED_1G;
		sfp_speed[slot] = SFP_SPEED_100M;
		sfp_speed[slot] = SFP_SPEED_AUTO;
	sfp_pins_last |= 0x1 << (slot << 2);
		uint8_t phy_type = machine.sds_settings[sds].sds_settings_t.ephy.type;
	__xdata uint32_t bw = 0;
	if (hex_size == 0 || hex_size > 4)
		*(((uint8_t *) &bw) + hex_size) = hexvalue[i++];
	} while (hex_size);
	__xdata uint32_t rate;
	__xdata uint8_t *p;
		if (++type == STORM_TYPES)
