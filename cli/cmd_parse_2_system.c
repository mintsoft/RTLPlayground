#include "cmd_parse_2_system.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __xdata struct syslog_state syslog_state;
extern __xdata struct dhcp_state dhcp_state;
extern __code const struct machine machine;
extern __xdata struct ntp_state ntp_state;
extern __xdata uint16_t session_timeout;
extern __xdata uint16_t management_vlan;
extern __xdata char passwd[21];

// system dns server
// system dns show
void cmd_parse_system_dns(void)
{
}
// system dns server 1.2.3.4 [5.6.7.8]
void cmd_parse_system_dns_server(void)
{
}


// system dst [off|eu|us]
void cmd_parse_system_dst(void)
{
}

// system factory-reset
void cmd_parse_system_factory_reset(void)
{
}

// system hostname set <name>
// system hostname show
void cmd_parse_system_hostname(void)
{
}

// system hostname set blah
void cmd_parse_system_hostname_set(void)
{
}

void cmd_parse_system_hostname_show(void)
{
}

// system ip show
void cmd_parse_system_ip_show(void)
{
}

// system ip
void cmd_parse_system_ip(void)
{
}

// system ip static 10.10.10.10/24
void cmd_parse_system_ip_static(void)
{
}

// system ip gateway <ip>
void cmd_parse_system_ip_gateway(void)
{
}

// system mac set xxx
// system mac show
void cmd_parse_system_mac(void)
{
}

void cmd_parse_system_mac_show(void)
{
}
void cmd_parse_system_mac_set(void)
{
}


// system mac-table [show|clear]
void cmd_parse_system_mac_table(void)
{
}

// system mgmt-vlan show
void cmd_parse_system_mgmt_vlan_show(void)
{
}

// system mgmt-vlan set x
void cmd_parse_system_mgmt_vlan_set(void)
{
}

// system mgmt-vlan [set|show]
void cmd_parse_system_mgmt_vlan(void)
{
}

// system ntp show
void cmd_parse_system_ntp_show(void)
{
}

// system ntp
void cmd_parse_system_ntp(void)
{
}

void cmd_parse_system_ntp_interval(void)
{
}

void cmd_parse_system_ntp_timezone(void)
{
}
// system ntp server blah
void cmd_parse_system_ntp_server(void)
{
}


// system password
void cmd_parse_system_password(void)
{
}

// system reboot
void cmd_parse_system_reboot(void)
{
}

// system session-timeout blah
void cmd_parse_system_session_timeout(void)
{
}

// system syslog [server|port|on|off|show]
void cmd_parse_system_syslog(void)
{
}

void cmd_parse_system_syslog_server(void)
{
}

// system syslog port blah
void cmd_parse_system_syslog_port(void)
{
}

// system syslog show
void cmd_parse_system_syslog_show(void)
{
}

// system version
void cmd_parse_system_version(void)
{
}

void print_sw_version(void) __banked {
}