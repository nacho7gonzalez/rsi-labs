#ifndef AUTO_START_H
#define AUTO_START_H

#include "contiki.h"

PROCESS(udp_server, "UDP server");
PROCESS(udp_client_process, "UDP client");
AUTOSTART_PROCESSES(&udp_server, &udp_client_process);

#endif
