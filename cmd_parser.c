void cmd_parse_port_NUMBER_eee(void)
{
	cmd_at_least_words(4);

	if (cmd_compare(3, "show")) {
		cmd_expect_words(4);
		port_eee_status(phy_settings.port);
