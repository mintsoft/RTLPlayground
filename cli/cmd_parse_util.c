/*
	// return (l >= 'a' && l <= 'z') || (l >= 'A' && l <= 'Z');
	// Make it lowercase
	l |= 0x20;
	l -= 'a';
	return (l <= ('z'-'a'));
	return 0;
