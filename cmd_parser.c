	phy_settings.port = atoi_results_u8;
	write_char('\n');
			print_string(" - Rate: "); print_byte(sfp_buf[1]);
			print_string("  Encoding: "); print_byte(sfp_buf[0]);
	if (sds < 0 || machine.sds_settings[sds].usage != SDS_SFP) {
	} else {
