	}else if (cmd_compare(2, "on")) {
		syslog_start();
		cmd_parse_system_syslog_show();
