CONTIKI_PROJECT = Tarea1
all: $(CONTIKI_PROJECT)

# Ruta al sistema de contiki
CONTIKI = ../../..

# Archivos fuente
#PROJECT_SOURCEFILES += udp-server.c
#PROJECT_SOURCEFILES += udp-client.c

CFLAGS += -DSHELL
MODULES += os/services/shell

include $(CONTIKI)/Makefile.include
