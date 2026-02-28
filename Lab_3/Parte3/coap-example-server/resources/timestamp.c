#include "contiki.h"
#include "clock.h"
#include "timestamp.h"

// Offset entre clock_seconds() y UNIX epoch
static long int timestamp_offset_segundos = 0;

unsigned long timestamp_get(void){
	return (unsigned long)(clock_seconds() + timestamp_offset_segundos);
}

void timestamp_set(unsigned long int t){
	timestamp_offset_segundos = (long int)t - clock_seconds();
}
