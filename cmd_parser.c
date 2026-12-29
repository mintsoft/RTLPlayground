#pragma codeseg BANK2
#pragma constseg BANK2
extern __code const struct machine machine;
{
}
{
}
{
	}
}
{
		} else {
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
	}
}
}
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
		return;
		return;
		return;
		return;
}
{
		return;
		return;
	}
}
{
		}
	}
}
{
}
{
	uint16_t members = 0;
	while (w < cmd_words_len) {
	}
}
{
	}
}
{
	} else {
	}
}
{
	__xdata uint16_t rx_pmask = 0;
	__xdata uint16_t tx_pmask = 0;
	while (w < cmd_words_len) {
		uint8_t idx = cmd_words_b[w++];
		if (ret == 0)
		idx += ret;
		ret = cmd_buffer[idx];
		if (ret == 't' || ret == 'r')
			idx++;
		if (!cmd_is_space_or_nul(idx))
		if (ret != 't')
			rx_pmask |= pmask;
		if (ret != 'r')
			tx_pmask |= pmask;
	}
}
{
	}
		else
			return;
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
{
	}
}
{
	}
}
{
	__xdata uint32_t bw = 0;
	if (hex_size == 0 || hex_size > 4)
	uint8_t i = 0;
	do {
		hex_size--;
		*(((uint8_t *) &bw) + hex_size) = hexvalue[i++];
	} while (hex_size);
	if (bw < 16)
}
{
	__xdata uint32_t rate;
	__xdata uint8_t *p;
		if (++type == STORM_TYPES)
	}
	} else {
				return;
				return;
				return;
}
{
		return;
}
{
}
{
}
