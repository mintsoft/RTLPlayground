	print_short(mtu);
	write_char('\n');
	__xdata uint32_t bw = 0;
	bandwidth_ingress_fc(phy_settings.port);
