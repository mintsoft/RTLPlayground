// Prints an IPv4 address.
void print_ip(__xdata uint8_t * ptr) __banked
{
	uint8_t idx = 0;
	uint8_t num;
	while(1) {
		num = *ptr++;
		itoa(num);
		if (++idx == 4)
			break;
		write_char('.');
	}
}
// Prints a MAC address.
void print_mac(__xdata uint8_t *ptr) __banked
{
	uint8_t idx = 0;
	uint8_t num;
	while (1) {
		num = *ptr++;
		print_byte(num);
		if (++idx == 6)
			break;
		write_char(':');
	}
}
{
}
{
}
