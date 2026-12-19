#pragma codeseg BANK2
#pragma constseg BANK2
	uint16_t reg = hexvalue[0];
		reg |= hexvalue[1];
	print_string("REGGET: ");
	print_short(reg);
	print_string(": VAL: ");
	reg_read_m(reg);
	print_sfr_data();
	uint16_t reg = hexvalue[0];
		reg |= hexvalue[1];
	// zero sfr memory data
	sfr_set_zero();
	// copy data over sfr memory
	uint8_t offset = 4 - hex_size;
	while(hex_size) {
		sfr_data[offset + hex_size] = hexvalue[hex_size];
	print_string("REGSET: ");
	print_short(reg);
	reg_write_m(reg);
	print_string(": VAL: ");
	print_sfr_data();
	__xdata uint8_t sds_id, page, reg, hex_size;
	sds_id = atoi_results_u8;
	page = hexvalue[0];
	reg = hexvalue[0];
	print_string("SDSGET: ");
	print_string(":0x");
	print_byte(page);
	print_string(":0x");
	print_byte(reg);
	print_string(": VAL: ");
	sds_read(sds_id, page, reg);
	print_phy_data();
	__xdata uint8_t sds_id, page, reg, hex_size;
	__xdata uint16_t val;
	sds_id = atoi_results_u8;
	page = hexvalue[0];
	reg = hexvalue[0];
	val = hexvalue[0];
		val |= hexvalue[1];
	print_string("SDSSET: ");
	print_string(":0x");
	print_byte(page);
	print_string(":0x");
	print_byte(reg);
	print_string(": VAL: ");
	sds_write_v(sds_id, page, reg, val);
	print_short(val);
