	members |= PMASK_CPU;
	port_isolate(phy_settings.port, members);
	cmd_status = CMD_OK;
}

// port 1 isolation limit-to 2 3 4
