#ifndef TIMESTAMP_H_
#define TIMESTAMP_H_

// Devuelve tiempo UNIX actual almacenado
unsigned long timestamp_get(void);

// Ajusta la hora UNIX: Recibe segudos desde 1970
void timestamp_set(unsigned long int t);

#endif

