void cmd_parse_port_NUMBER_mirror_from_ports(void)
{
	cmd_at_least_words(5);

	uint8_t w = 4;
	__xdata uint16_t rx_pmask = 0;
