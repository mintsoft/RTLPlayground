#include "cmd_parse_2_vlan.h"

#include "cmd_parser.h"
#include "cmd_parse_util.h"
#include "../rtl837x_port.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __xdata uint16_t vlan_ptr;
extern __xdata uint8_t vlan_names[VLAN_NAMES_SIZE];
extern __code const uint8_t * __code const hex;

// vlan 2 remove
void cmd_parse_vlan_NUMBER_remove(void)
{
}

char vlan_exists(void)
{
}

//vlan 2 name <name>
void cmd_parse_vlan_NUMBER_name(void)
{
}

// vlan 2 show
void cmd_parse_vlan_NUMBER_show(void)
{
}

// vlan 2 show
// vlan 2 name <name>
// vlan 2 remove
// vlan 2 create
void cmd_parse_vlan_NUMBER(void)
{
}
