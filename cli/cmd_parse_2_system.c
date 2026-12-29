	uint16_t new_mgmt_vlan = atoi_results_short;
	port_l2_static_mgmt(uip_ethaddr.addr, management_vlan, true);
	} else if (cmd_compare(2, "off")) {
		syslog_start();
// system syslog port blah
