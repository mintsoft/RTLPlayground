#pragma codeseg BANK2
#pragma constseg BANK2
{
		}
		}
		}
	}
}
{
}
{
	}
}
{
		write_char(':');
	}
}
{
		return;
		return;
		return;
	}
	write_char('\n');
}
{
		return;
		return;
		return;
	}
		return;
	}
	write_char('\n');
}
{
		return;
	uint16_t reg = hexvalue[0];
	if (hex_size == 2) {
		reg <<= 8;
		reg |= hexvalue[1];
	}
	print_string("REGGET: ");
	print_short(reg);
	print_string(": VAL: ");
	reg_read_m(reg);
	print_sfr_data();
	write_char('\n');
}
{
	uint16_t reg = hexvalue[0];
	if (hex_size == 2) {
		reg <<= 8;
		reg |= hexvalue[1];
	}
	// zero sfr memory data
	sfr_set_zero();
	// copy data over sfr memory
	uint8_t offset = 4 - hex_size;
	while(hex_size) {
		hex_size -= 1;
		sfr_data[offset + hex_size] = hexvalue[hex_size];
	}
	print_string("REGSET: ");
	print_short(reg);
	reg_write_m(reg);
	print_string(": VAL: ");
	print_sfr_data();
	write_char('\n');
}
{
}
{
}
{
	__xdata uint8_t sds_id, page, reg, hex_size;
	sds_id = atoi_results_u8;
	page = hexvalue[0];
	reg = hexvalue[0];
	print_string("SDSGET: ");
	itoa(sds_id);
	print_string(":0x");
	print_byte(page);
	print_string(":0x");
	print_byte(reg);
	print_string(": VAL: ");
	sds_read(sds_id, page, reg);
	print_phy_data();
	write_char('\n');
}
{
	__xdata uint8_t sds_id, page, reg, hex_size;
	__xdata uint16_t val;
	sds_id = atoi_results_u8;
	page = hexvalue[0];
	reg = hexvalue[0];
	val = hexvalue[0];
	if (hex_size == 2) {
		val <<= 8;
		val |= hexvalue[1];
	}
	print_string("SDSSET: ");
	itoa(sds_id);
	print_string(":0x");
	print_byte(page);
	print_string(":0x");
	print_byte(reg);
	print_string(": VAL: ");
	sds_write_v(sds_id, page, reg, val);
	print_short(val);
	write_char('\n');
}
