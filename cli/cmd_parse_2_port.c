void cmd_parse_port_NUMBER_lldp(void)
{
	cmd_expect_words(4);

	if (cmd_compare(3, "block")) {
