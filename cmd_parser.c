void cmd_parse_system_ip(void)
{
	cmd_at_least_words(3);

	if (cmd_compare(2, "dhcp")) {
