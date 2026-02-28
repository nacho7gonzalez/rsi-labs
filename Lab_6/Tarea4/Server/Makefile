CONTIKI_PROJECT = tarea2S
all: $(CONTIKI_PROJECT)

# Ruta al sistema de contiki
CONTIKI = ../../../..

# Archivos fuente
PROJECT_SOURCEFILES += udp-server.c

MODULES += os/services/shell
MODULES += os/services/simple-energest
MAKE_MAC = MAKE_MAC_TSCH

include $(CONTIKI)/Makefile.include
