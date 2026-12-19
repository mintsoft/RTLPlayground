#include "cmd_parse_2_stp.h"
#pragma codeseg BANK2
#pragma constseg BANK2

extern __xdata uint32_t stp_cli_cost;

// [port|lag] 1 stp-cost [auto|99999]
void parse_and_set_stp_port_cost(uint8_t port)
{
}

// [port|lag] 1 stp [on|off|mcheck]
void parse_and_set_stp_state(uint8_t port)
{
}

// [port|lag] 1 stp-edge [on|auto|off]
void parse_and_set_stp_edge(uint8_t port)
{
}

// [port|lag] 1 stp-p2p [on|auto|off]
void parse_and_set_stp_p2p(uint8_t port)
{
}

// [port|lag] 1 stp-priority 240
void parse_and_set_stp_priority(uint8_t port)
{
}

// [port|lag] 1 stp-guard [none|bpdu|root]
void parse_and_set_stp_guard(uint8_t port)
{
}

// [port|lag] 1 stp-filter [on|off]
void parse_and_set_stp_filter(uint8_t port)
{
}