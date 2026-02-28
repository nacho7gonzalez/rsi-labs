CONTIKI_PROJECT = Tarea3
all: $(CONTIKI_PROJECT)

# Ruta al sistema de contiki
CONTIKI = ../../..

# Archivos fuente
#PROJECT_SOURCEFILES += udp-server.c
#PROJECT_SOURCEFILES += udp-client.c

CFLAGS += -DSHELL
MODULES += os/services/shell
MODULES += os/services/orchestra
MAKE_MAC = MAKE_MAC_TSCH

include $(CONTIKI)/Makefile.include
