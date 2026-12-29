	uint8_t neg = 0, h = 0, m = 0, n = 0;
	uint16_t v;
	if (*s == '+' || *s == '-')
		neg = *s++ == '-';
	while (*s >= '0' && *s <= '9') {
		h = h * 10 + (*s++ - '0');
		if (++n > 2)
	if (!n)
	if (*s == ':') {
		s++;
		if (s[0] < '0' || s[0] > '9' || s[1] < '0' || s[1] > '9')
		m = (s[0] - '0') * 10 + s[1] - '0';
		s += 2;
	if ((*s && *s != ' ') || (m && m != 30 && m != 45))
	v = (uint16_t)h * 60 + m;
	if (v > (neg ? 720 : 840))
	ntp_state.offset = neg ? -(int16_t)v : (int16_t)v;
		ntp_start();
