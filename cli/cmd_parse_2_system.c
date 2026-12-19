#pragma codeseg BANK2
#pragma constseg BANK2
extern __code const struct machine machine;
extern __xdata uint16_t session_timeout;
extern __xdata uint16_t management_vlan;
{
}
{
}
{
	}
}
{
}
{
	}
}
{
	}
}
}
	}
}
	}
}
{
	}
}
{
	}
}
{
	}
}
{
}
{
		return;
	if ((mac_parse_result[0] & 0x01) || ((mac_parse_result[0] | mac_parse_result[1] | mac_parse_result[2]) == 0)) {
		return;
	}
	// Swap the static management entry over to the new address: remove the
	// old one (still in uip_ethaddr) before overwriting it.
	port_l2_static_mgmt(uip_ethaddr.addr, management_vlan, true);
	memcpy(uip_ethaddr.addr, mac_parse_result, 6);
	port_l2_static_mgmt(uip_ethaddr.addr, management_vlan, false);
	print_string("MAC set to: ");
	print_mac(uip_ethaddr.addr);
}
{
	}
}
{
}
{
}
{
	if (cmd_compare(2, "show")) {
	}
}
{
}
{
	}
}
{
		return;
}
{
	}
		return;
			return;
	}
		return;
		return;
}
{
}
{
	}
}
{
}
{
		return;
}
{
	}
}
{
		return;
}
{
		return;
		syslog_start();
}
{
	}
}
{
}
void print_sw_version(void) __banked {
	print_string("Software version: " VERSION_SW);
	print_string("\nBuild date: " BUILD_DATE);
	print_string("\nCompiler: SDCC " STR(__SDCC_VERSION_MAJOR) "." STR(__SDCC_VERSION_MINOR) "." STR(__SDCC_VERSION_PATCH) " #" STR(__SDCC_REVISION));
	print_string("\nToolchain: " SDCC_TOOLCHAIN);
	print_string("\nHardware: ");
	print_string(machine.machine_name);
	write_char('\n');
}
