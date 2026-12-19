			print_port_ingress_filter_mode(mode); write_char('\n');
		}
	}
	return;
err:
	cmd_error("ingress [p]<u/t/a>...\n");
