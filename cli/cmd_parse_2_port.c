		members |= ((uint16_t)1) << atoi_results_u8;
	}

	port_isolate(phy_settings.port, members);
	cmd_status = CMD_OK;
}

// port x mirror-from [none|show]
