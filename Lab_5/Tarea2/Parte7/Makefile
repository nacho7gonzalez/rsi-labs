CONTIKI_PROJECT = Tarea2_Parte7
all: $(CONTIKI_PROJECT)

# Ruta al sistema de contiki
CONTIKI = ../../../..

# Archivos fuente
#PROJECT_SOURCEFILES += udp-server.c
#PROJECT_SOURCEFILES += udp-client.c

CFLAGS += -DSHELL
MODULES += os/services/shell
MAKE_MAC = MAKE_MAC_TSCH

include $(CONTIKI)/Makefile.include
