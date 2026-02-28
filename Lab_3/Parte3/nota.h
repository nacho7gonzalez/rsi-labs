#ifdef CONTIKI_TARGET_CC26X0_CC13X0
#pragma message ("Utilizando el target cc26x0-cc13x0")
#include "batmon-sensor.h"
extern coap_resource_t res_batmon;
#else
#pragma message ("Utilizando n target distinto al cc26x0-cc13x0")
#endif
