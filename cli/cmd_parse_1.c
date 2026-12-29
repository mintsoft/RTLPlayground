extern __xdata struct flash_region_t flash_region;
extern __xdata uint16_t management_vlan;
	v = SFR_DATA_U16;
	itoa(((v & 0x7f) * 10) >> 7);
	print_string(" C\n");
