#include "cmd_parse_stp.h"
#include "cmd_parse_1.h"
#include "cmd_parse_util.h"

#define TIMES_OK(h, m, f)       ((uint16_t)2 * ((f) - 1) >= (m) && (m) >= (uint16_t)2 * ((h) + 1))

#pragma codeseg BANK2
#pragma constseg BANK2

__xdata uint32_t stp_cli_cost;
__xdata uint8_t  stp_cli_val;

/*
 * ROB TODO: ON REMOVAL OF THE BACK COMPAT HANDLERS
 * we need to clean up the port etc from here
 * this should be only global STP settings, all
 * port/lag should be moved to be on port x stp-*
 */

void cmd_parse_stp__(void) __banked __reentrant
{
}
