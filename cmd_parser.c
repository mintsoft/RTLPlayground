		bits = bits > 8 ? bits - 8 : 0;
	}
	uip_ipaddr(&uip_netmask, mask[0], mask[1], mask[2], mask[3]);
