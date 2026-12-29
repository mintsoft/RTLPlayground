#include "cmd_parse_2_port.h"
#include "cmd_parse_2_stp.h"
#include "../rtl837x_common.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __xdata bool lldp_enabled;
extern __code const struct machine machine;

static __code const char * __code const storm_types[STORM_TYPES] = { "bcast", "mcast", "ucast", "umcast" };

// port <port> <keyword> ...
#define PORT_CMDS(X) \
	X("show",            cmd_parse_port_NUMBER_show) \
	X("name",            cmd_parse_port_NUMBER_name) \
	X("cabletest",       cmd_parse_port_NUMBER_cabletest) \
	X("speed",           cmd_parse_port_NUMBER_speed) \
	X("down",            cmd_parse_port_NUMBER_down) \
	X("up",              cmd_parse_port_NUMBER_up) \
	X("mtu",             cmd_parse_port_NUMBER_mtu) \
	X("lldp",            cmd_parse_port_NUMBER_lldp) \
	X("stp",             cmd_parse_port_NUMBER_stp) \
	X("stp-edge",        cmd_parse_port_NUMBER_stp_edge) \
	X("stp-cost",        cmd_parse_port_NUMBER_stp_cost) \
	X("stp-p2p",         cmd_parse_port_NUMBER_stp_p2p) \
	X("stp-priority",    cmd_parse_port_NUMBER_stp_priority) \
	X("stp-guard",       cmd_parse_port_NUMBER_stp_guard) \
	X("stp-filter",      cmd_parse_port_NUMBER_stp_filter) \
	X("pvid",            cmd_parse_port_NUMBER_pvid) \
	X("untagged",        cmd_parse_port_NUMBER_untagged) \
	X("tagged",          cmd_parse_port_NUMBER_tagged) \
	X("remove-untagged", cmd_parse_port_NUMBER_remove_untagged) \
	X("remove-tagged",   cmd_parse_port_NUMBER_remove_tagged) \
	X("isolation",       cmd_parse_port_NUMBER_isolation) \
	X("mirror-from",     cmd_parse_port_NUMBER_mirror_from) \
	X("eee",             cmd_parse_port_NUMBER_eee) \
	X("bw",              cmd_parse_port_NUMBER_bw) \
	X("storm",           cmd_parse_port_NUMBER_storm) \
	X("ingress-filter",  cmd_parse_port_NUMBER_ingress_filter) \
	X("pause",           cmd_parse_port_NUMBER_pause)
CMD_PARSER_TABLE(port_cmds, PORT_CMDS);

void cmd_parse_port_NUMBER(void)
{
}

// port 1 show
void cmd_parse_port_NUMBER_show(void)
{
}

// port 1 name hello
void cmd_parse_port_NUMBER_name(void)
{
}

// port 1 cabletest [run|show]
void cmd_parse_port_NUMBER_cabletest(void)
{
}

void cmd_parse_port_NUMBER_cabletest_show(void)
{
}
void cmd_parse_port_NUMBER_cabletest_run(void)
{
}

void set_phy_speed(void)
{
}

void set_sfp_speed(int8_t slot)
{
}

//port 1 speed <x> <duplex>
void cmd_parse_port_NUMBER_speed(void)
{
}

//port 1 down
void cmd_parse_port_NUMBER_down(void)
{
}

//port 1 up
void cmd_parse_port_NUMBER_up(void)
{
}

//port 1 mtu 1500
void cmd_parse_port_NUMBER_mtu(void)
{
}

//port 1 lldp [permit|block]
void cmd_parse_port_NUMBER_lldp(void)
{
}

//port 1 stp [on|off|mcheck]
void cmd_parse_port_NUMBER_stp(void)
{
}

// port 1 stp-edge [on|auto|off]
void cmd_parse_port_NUMBER_stp_edge(void)
{
}

// port 1 stp-cost [auto|1234]
void cmd_parse_port_NUMBER_stp_cost(void)
{
}

// port 1 stp-p2p [on|auto|off]
void cmd_parse_port_NUMBER_stp_p2p(void)
{
}

// port 1 stp-priority 1234
void cmd_parse_port_NUMBER_stp_priority(void)
{
}

// port 1 stp-guard [bpdu|root|none]
void cmd_parse_port_NUMBER_stp_guard(void)
{
}

// port 1 stp-filter [on|off]
void cmd_parse_port_NUMBER_stp_filter(void)
{
}

// port 1 pvid 4
// this permits setting to pvid 0 to drop all untagged
void cmd_parse_port_NUMBER_pvid(void)
{
}

// port 1 untagged 3
void cmd_parse_port_NUMBER_untagged(void)
{
}

// port 1 remove-tagged 4
void cmd_parse_port_NUMBER_tagged(void)
{
}

// port 1 untagged 3
void cmd_parse_port_NUMBER_remove_untagged(void)
{
}

// port 1 remove-tagged 4
void cmd_parse_port_NUMBER_remove_tagged(void)
{
}

// port 9 isolation limit-to
void cmd_parse_port_NUMBER_isolation(void)
{
}

// port 1 isolation show
void cmd_parse_port_NUMBER_isolation_show(void)
{
}
// port 1 isolation off
void cmd_parse_port_NUMBER_isolation_off(void)
{
}

// port 1 isolation limit-to 2 3 4
void cmd_parse_port_NUMBER_isolation_limit_to(void)
{
}

// port x mirror-from [none|show]
// port x mirror-from ports 2 3 4 5]
void cmd_parse_port_NUMBER_mirror_from(void)
{
}

// port 1 mirror-from none
void cmd_parse_port_NUMBER_mirror_from_none(void)
{
}

// port 1 mirror-from show
void cmd_parse_port_NUMBER_mirror_from_show(void)
{
}

// port x mirror-from ports 3 4 5
void cmd_parse_port_NUMBER_mirror_from_ports(void)
{
}

// port 1 eee [show|disable|speed]
void cmd_parse_port_NUMBER_eee(void)
{
}

void cmd_parse_port_NUMBER_eee_speed(void)
{
}

// port 1 bw [in|out|show]
void cmd_parse_port_NUMBER_bw(void)
{
}

uint8_t cmd_parse_port_NUMBER_bw_in_fc_HEX(__xdata uint32_t *bw)
{
}

// port 1 bw in fc ffff
void cmd_parse_port_NUMBER_bw_in_drop(void)
{
}

// port 1 bw in fc ffff
void cmd_parse_port_NUMBER_bw_in_fc(void)
{
}

// port 1 bw in [drop|fc|off] <hex>
void cmd_parse_port_NUMBER_bw_in(void)
{
}

//port 1 bw out [off|limit] <hex>
void cmd_parse_port_NUMBER_bw_out(void)
{
}

// port 1 bw out limit ffff
void cmd_parse_port_NUMBER_bw_out_limit(void)
{
}

// port 1 bw-storm [bcast|mcast|ucast|umcast] <val> [pps|kbps]
// port 1 bw-storm [bcast|mcast|ucast|umcast] off
void cmd_parse_port_NUMBER_storm(void)
{
}

// port 1 ingress-filter x
void cmd_parse_port_NUMBER_ingress_filter(void)
{
}

// port 1 pause [tx-only|tx-only|auto|off]
void cmd_parse_port_NUMBER_pause(void)
{
}

bool sfp_print_measurements(uint8_t sfp)
{
}
