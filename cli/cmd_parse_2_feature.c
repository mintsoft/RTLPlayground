#include "cmd_parse_2_feature.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __xdata bool stp_enabled;
extern __xdata bool lldp_enabled;

void cmd_parse_feature_lldp(void)
{
}
void cmd_parse_feature_igmp(void)
{
}

void cmd_parse_feature_stp(void)
{
}

/*
		} else if (cmd_compare(0, "igmp")) {
			if (cmd_compare(1, "on"))
				igmp_enable();
			else if (cmd_compare(1, "off"))
				igmp_setup();
			else if (cmd_compare(1, "show"))
				igmp_show();
			else {
				cmd_error("igmp on|off|show\n");
			}
		} else if (cmd_compare(0, "lldp")) {
			if (cmd_compare(1, "on")) {
				print_string("LLDP enabled\n");
				lldp_enabled = 1;
				trap_rma_set(RTL837X_RMA0E_CONF, RTL837X_RMA_ACT_TRAP);
			} else if (cmd_compare(1, "off")) {
				print_string("LLDP disabled\n");
				if (lldp_enabled)
					lldp_shutdown(lldp_logical_port_status);
				lldp_enabled = 0;
				trap_rma_set(RTL837X_RMA0E_CONF, RTL837X_RMA_ACT_FORWARD);
			} else {
				cmd_error("Usage: lldp on|off\n");
			}
*/
