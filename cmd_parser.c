	if (cmd_arg_port_separator(cmd_words_b[1]) == 0)
		return;
	if (!MACHINE_PORT_VALID(atoi_results_u8) || machine.log_to_phys_port[atoi_results_u8] == NOP) {
