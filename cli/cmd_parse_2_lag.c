#pragma codeseg BANK2
#pragma constseg BANK2
extern __code const struct machine machine;
{
}
{
}
{
}
{
	__xdata uint16_t members = 0;
				if (members & 1) {
					print_phys_port(j);
					write_char(' ');
				}
			}
		}
	}
			return;
		members |= ((uint16_t)1) << atoi_results_u8;
	}
	} else {
	}
}
{
	uint8_t hash = 0;
	while (w < cmd_words_len) {
		if (cmd_compare(w, "spa"))
			hash |= LAG_HASH_SOURCE_PORT_NUMBER;
		else if (cmd_compare(w, "smac"))
			hash |= LAG_HASH_L2_SMAC;
		else if (cmd_compare(w, "dmac"))
			hash |= LAG_HASH_L2_DMAC;
		else if (cmd_compare(w, "sip"))
			hash |= LAG_HASH_L3_SIP;
		else if (cmd_compare(w, "dip"))
			hash |= LAG_HASH_L3_DIP;
		else if (cmd_compare(w, "sport"))
			hash |= LAG_HASH_L4_SPORT;
		else if (cmd_compare(w, "dport"))
			hash |= LAG_HASH_L4_DPORT;
		else {
		}
		w++;
	}
}
{
}
{
}
{
}
{
}
{
}
{
}
{
}
{
}
