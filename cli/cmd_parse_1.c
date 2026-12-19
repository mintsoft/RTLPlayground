#pragma codeseg BANK2
#pragma constseg BANK2
extern __code const struct machine machine;
extern __xdata bool lldp_enabled;
extern __xdata char passwd[21];
extern __xdata uint16_t session_timeout;
__xdata uint8_t vlan_names[VLAN_NAMES_SIZE];
__xdata uint16_t vlan_ptr;
__xdata uint8_t gpio_last_value[8] = { 0 };
__xdata uint8_t cmd_history[CMD_HISTORY_SIZE];
__xdata uint16_t cmd_history_ptr;
{
}
}
{
	do {
	do {
}
{
}
{
}
{
		return;
}
{
	if (cmd_words_len < 2) {
		return;
	}
	}
	}
	}
	}
	}
	}
	}
}
{
}
{
	int16_t v;
	reg_read(reg);
	v = SFR_DATA_U16;
	if (v < 0) {
		write_char('-');
		v = -v;
	}
	itoa(v >> 7);
	write_char('.');
	itoa(((v & 0x7f) * 10) >> 7);
	print_string(" C\n");
}
{
		return;
	}
}
{
}
{
}
{
}
{
		return;
		return;
}
