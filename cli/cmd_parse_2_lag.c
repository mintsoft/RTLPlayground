#include "cmd_parse_2_lag.h"
#include "cmd_parse_2_stp.h"

#pragma codeseg BANK2
#pragma constseg BANK2

extern __code const struct machine machine;

static void cmd_parse_lag_NUMBER_static(void)
{
}
static void cmd_parse_lag_NUMBER_lacp(void)
{
}

// lag <n> <keyword> ...
#define LAG_CMDS(X) \
	X("show",         cmd_parse_lag_NUMBER_show) \
	X("static",       cmd_parse_lag_NUMBER_static) \
	X("lacp",         cmd_parse_lag_NUMBER_lacp) \
	X("hash",         cmd_parse_lag_NUMBER_laghash) \
	X("stp",          cmd_parse_lag_NUMBER_stp) \
	X("stp-cost",     cmd_parse_lag_NUMBER_stp_cost) \
	X("stp-edge",     cmd_parse_lag_NUMBER_stp_edge) \
	X("stp-p2p",      cmd_parse_lag_NUMBER_stp_p2p) \
	X("stp-priority", cmd_parse_lag_NUMBER_stp_priority) \
	X("stp-guard",    cmd_parse_lag_NUMBER_stp_guard) \
	X("stp-filter",   cmd_parse_lag_NUMBER_stp_filter) \
	X("remove",       cmd_parse_lag_NUMBER_remove)
CMD_PARSER_TABLE(lag_cmds, LAG_CMDS);

void cmd_parse_lag_NUMBER(void)
{
}

// lag 1 show
void cmd_parse_lag_NUMBER_show(void)
{
}

// lag 1 static 1 2 4
// lag 1 lacp 1 2
void cmd_parse_lag_NUMBER_ports(uint8_t useLACP)
{
}

// lag 1 hash spa
void cmd_parse_lag_NUMBER_laghash(void)
{
}

void cmd_parse_lag_NUMBER_stp(void)
{
}

void cmd_parse_lag_NUMBER_stp_edge(void)
{
}

void cmd_parse_lag_NUMBER_stp_cost(void)
{
}

void cmd_parse_lag_NUMBER_stp_p2p(void)
{
}

void cmd_parse_lag_NUMBER_stp_priority(void)
{
}

void cmd_parse_lag_NUMBER_stp_guard(void)
{
}

void cmd_parse_lag_NUMBER_stp_filter(void)
{
}

// lag 1 remove
void cmd_parse_lag_NUMBER_remove(void)
{
}