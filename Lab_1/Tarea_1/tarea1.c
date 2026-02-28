
#include "contiki.h"
#include "batmon-sensor.h"
#include "dev/leds.h"
#include <stdio.h> /* For printf() */
/*---------------------------------------------------------------------------*/
PROCESS(measurement, "Temp and Vdd measurement");
AUTOSTART_PROCESSES(&measurement);
/*---------------------------------------------------------------------------*/
PROCESS_THREAD(measurement, ev, data)
{
  static struct etimer timer;
  static int temp_value;
  static int volt_value;

  PROCESS_BEGIN();
  leds_init();
  /* Setup a periodic timer that expires after 5 seconds. */
  etimer_set(&timer, CLOCK_SECOND * 5);

  SENSORS_ACTIVATE(batmon_sensor);

  while(1) {
    /* Wait for the periodic time  r to expire and then restart the timer. */
    PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&timer));
    /*MEDIDA DE TEMPERATURA*/
    temp_value = (temp_value + batmon_sensor.value(BATMON_SENSOR_TYPE_TEMP)) >> 1;
    printf("El promedio de temperatura es %d ---", temp_value);
    /*MEDIDA DE TENSION*/
    volt_value = (batmon_sensor.value(BATMON_SENSOR_TYPE_VOLT) * 125) >> 5;
    printf(" La medida de voltaje es %d\n\r", volt_value);
    leds_toggle(LEDS_ALL);
    etimer_reset(&timer);
  }

  PROCESS_END();
}
