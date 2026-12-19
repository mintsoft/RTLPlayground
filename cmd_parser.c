#pragma codeseg BANK2
#pragma constseg BANK2
extern __code const struct machine machine;
	if (cmd_words_len < 3)
	while (w < cmd_words_len) {
		members |= ((uint16_t)1) << atoi_results_u8;
	__xdata uint16_t rx_pmask = 0;
	__xdata uint16_t tx_pmask = 0;
	while (w < cmd_words_len) {
		uint8_t idx = cmd_words_b[w++];
		ret = cmd_buffer[idx];
		if (!cmd_is_space_or_nul(idx))
			rx_pmask |= pmask;
			tx_pmask |= pmask;
bool sfp_print_measurements(uint8_t sfp)
	if (!sfp_read_block(sfp, 92, 1))
	print_string("Options: "); print_byte(sfp_buf[0]); write_char('\n');
	if (!(sfp_options[sfp] & 0x40))
	if (!sfp_read_block(sfp, 224, 16))
	print_string("Temp: "); print_byte(sfp_buf[0]); print_byte(sfp_buf[1]); write_char('\n');
	print_string("Vcc: "); print_byte(sfp_buf[2]); print_byte(sfp_buf[3]); write_char('\n');
	print_string("TX Bias: "); print_byte(sfp_buf[4]); print_byte(sfp_buf[5]); write_char('\n');
	print_string("TX Power: "); print_byte(sfp_buf[6]); print_byte(sfp_buf[7]); write_char('\n');
	print_string("RX Power: "); print_byte(sfp_buf[8]); print_byte(sfp_buf[9]); write_char('\n');
	print_string("Laser: "); print_byte(sfp_buf[10]); print_byte(sfp_buf[11]); write_char('\n');
	print_string("State: "); print_byte(sfp_buf[14]); write_char('\n');
