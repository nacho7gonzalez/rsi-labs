/* Librerias necesarias */
#include "contiki.h"
#include "dev/leds.h"
#include "batmon-sensor.h"
#include <stdio.h>

/* Creación del proceso para las mediciones */
PROCESS(sens, "Sensor Process");
PROCESS(publ, "Publisher Process");
AUTOSTART_PROCESSES(&sens, &publ);

/* Variables globales */
static struct etimer timer; // Variable para implementar la periodicidad en la medicion
static int temp_avg = 0; // Variable para alojar el promedio de las temperaturas con IIR

/* Implementacion de los procesos */
PROCESS_THREAD(sens, ev, data) {

	/* Definicion de variables*/
	static int temp, volt; // Variables para las mediciones
	static int alpha = 0.5; // Valor para el filtro IIR
	static int t1 = 1; // Bandera para corroborar primer medida de temperatura

	PROCESS_BEGIN(); // Comienzo del evento 'sens'

	SENSORS_ACTIVATE(batmon_sensor); // Activo los sensores batmon

	while(1) {
		etimer_set(&timer, 5*CLOCK_SECOND); // Pongo el timer a contar 5 segundos
		PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&timer)); // Aguardo a que el timer termine de contar

		temp = batmon_sensor.value(BATMON_SENSOR_TYPE_TEMP); // Mido temperatura
		volt = (125 * batmon_sensor.value(BATMON_SENSOR_TYPE_VOLT)) >> 5; // Mido voltaje (ADC) y convierto a mV (*125 y >>5)

		if(t1) {
			temp_avg = temp;
			t1 = 0;
		} else temp_avg = alpha*temp + (1 - alpha)*temp_avg; // Formula IIR

		static int values[2]; // Arreglo para alojar las mediciones sensadas
		values[0] = temp_avg;
		values[1] = volt;

		process_post(&publ, PROCESS_EVENT_MSG, (void *)values); // Indico al proceso publ que hay datos disponibles
	}

	PROCESS_END(); // Finaliza el proceso 'sens'
}

PROCESS_THREAD(publ, ev, data) {

	PROCESS_BEGIN(); // Comienza el proceso 'publ'

	while(1) {
		PROCESS_WAIT_EVENT(); // Se espera a cualquier evento

		if(ev == PROCESS_EVENT_MSG) { // Corroboro si el evento es de tipo MSG
			int *values = (int *)data; // Alojo la informacion del evento en el arreglo values
			printf("Temperatura promedio: %d °C ---", values[0]);
			printf(" Tensión: %d mV\n\r", values[1]);
			leds_toggle(LEDS_ALL); // Conmuto leds
		}
	}

	PROCESS_END(); // Finaliza el proceso 'publ'
}

