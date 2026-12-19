	uint8_t neg = 0, h = 0, m = 0, n = 0;
		if (s[0] < '0' || s[0] > '9' || s[1] < '0' || s[1] > '9')
	v = (uint16_t)h * 60 + m;
	if (v > (neg ? 720 : 840))
	ntp_state.offset = neg ? -(int16_t)v : (int16_t)v;
