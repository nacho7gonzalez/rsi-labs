//librerias
#include "contiki.h"
#include "dev/leds.h"
#include "dev/button-hal.h"
#include "batmon-sensor.h"
#include <stdio.h>

//DEFINO PARA DISTINGUIR ENTRE TEMP, TENSION Y BOTON

typedef enum{
    EVT_TEMP = 1,
    EVT_VOLT = 2,
    EVT_BTN = 3
} msg_kind_t;

typedef struct {
    msg_kind_t kind;
    int value1;
} msg_t;

static msg_t msg_temp, msg_volt, msg_btn;


//definicion de procesos
PROCESS(sens, "sensor process");
PROCESS(publ, "publisher process");
PROCESS(btn, "button process");
AUTOSTART_PROCESSES(&sens, &publ, &btn);


//Proceso 1: mide periodicamente y publica temp y Vdd (mV)
PROCESS_THREAD(sens, ev, data) {
    static struct etimer timer;
    static int temp_avg = 0;

    PROCESS_BEGIN();

    SENSORS_ACTIVATE(batmon_sensor); //activo el de temp y el de tension de alimentacion
    etimer_set(&timer, 5 * CLOCK_SECOND); //PERIODO DE 5 s

    while (1) {
        PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&timer));

        int temp = batmon_sensor.value(BATMON_SENSOR_TYPE_TEMP);
        int volt = (batmon_sensor.value(BATMON_SENSOR_TYPE_VOLT) * 125) >> 5; //DEJO EN mV

        temp_avg = (temp_avg + temp) >> 1;

        msg_temp.kind = EVT_TEMP;
        msg_temp.value1 = temp_avg;
        process_post(&publ, PROCESS_EVENT_MSG, &msg_temp);

        msg_volt.kind = EVT_VOLT;
        msg_volt.value1 = volt;
        process_post(&publ, PROCESS_EVENT_MSG, &msg_volt);

        etimer_reset(&timer);
    }

    PROCESS_END();
}

PROCESS_THREAD(publ, ev, data){

    PROCESS_BEGIN();

    leds_init();

    while(1){
        PROCESS_WAIT_EVENT();

        if (ev == PROCESS_EVENT_MSG && data != NULL){
            msg_t *m = (msg_t *)data;

            switch(m->kind){
                case EVT_TEMP:
                    printf("[Temperatura] promedio = %d C ---", m->value1);
                    break;

                case EVT_VOLT:
                    printf(" [Tension] Vdd = %d mV\n\r", m->value1);
                    leds_toggle(LEDS_ALL); //conmuto leds al recibir datos
                    break;

                case EVT_BTN:
                    printf("[Boton] presionado %d veces \n\r", m->value1);
                    leds_toggle(LEDS_ALL);
                    break;

                default:
                    break;

            }
        }
    }

    PROCESS_END();
}

PROCESS_THREAD(btn, ev, data){
    static uint32_t cont_btn = 0;
    //static button_hal_button_t *btn;

    PROCESS_BEGIN();

    while(1){
        PROCESS_WAIT_EVENT();

        if (ev == button_hal_press_event){
            //btn = (button_hal_button_t *)data;
            cont_btn++;
            msg_btn.kind = EVT_BTN;
            msg_btn.value1 = (int)cont_btn;
            process_post(&publ, PROCESS_EVENT_MSG, &msg_btn);
        }
    }

    PROCESS_END();
}
