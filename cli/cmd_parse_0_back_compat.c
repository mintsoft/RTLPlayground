#include "cmd_parse_0_back_compat.h"

#include "cmd_parse_stp.h"
#include "cmd_parse_util.h"
#include "cmd_parse_2_port.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __xdata struct dhcp_state dhcp_state;
extern __code const struct machine machine;
extern __xdata struct flash_region_t flash_region;
extern __xdata bool lldp_enabled;
extern __xdata uint16_t management_vlan;
extern __xdata char passwd[21];
extern __xdata uint8_t sfr_data[4];
extern __xdata uint16_t session_timeout;
extern __code const uint8_t * __code const hex;

extern __xdata uint8_t vlan_names[VLAN_NAMES_SIZE];
extern __xdata char port_names[9][PORT_NAME_SIZE];

extern __xdata uint16_t vlan_ptr;

static inline uint8_t isnumber(uint8_t l)
{
}

static inline uint8_t isletter(uint8_t l)
{
}

void cmd_parse_netmask__(void)
{
}

void cmd_parse_passwd__(void)
{
}


void cmd_parse_eee__(void)
{
}

void cmd_parse_gw__(void)
{
}

void cmd_parse_hostname__(void)
{
}

void cmd_parse_igmp__(void)
{
}

bool vlan_ingress_mode_parse__(char c, __xdata vlan_ingress_mode_t *mode)
{
}


void cmd_parse_ingress__(void)
{
}

void cmd_parse_ip__(void)
{
}

void cmd_parse_lacp__(void)
{
}

void cmd_parse_lag__(void)
{
}

void cmd_parse_laghash__(void)
{
}

// Sets the management MAC from a "mac <aa:bb:cc:dd:ee:ff>" command (or prints
// the current one with a bare "mac"). Refuses blank/multicast/all-zero-OUI
// addresses so the running MAC stays reachable, and
// re-registers the static L2 management entry so the change applies without a
// reboot. As a regular command a "mac ..." line in the startup config applies
// on every boot (execute_config runs before the final static L2 entry).
void cmd_parse_mac__(void)
{
}

void cmd_parse_mtu__(void)
{
}

void cmd_parse_port__(void)
{
}

void cmd_parse_pvid__(void)
{
}

void cmd_parse_session__(void)
{
}

void cmd_parse_sfp__(void)
{
}

void cmd_parse_vlan__(void)
{
}

//remove these
void back_compat_handlers(void)
{
}