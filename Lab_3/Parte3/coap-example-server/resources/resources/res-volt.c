
#include "contiki.h"
#include <limits.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "coap-engine.h"
#include "dev/temperature-sensor.h"

#define CONTIKI_TARGET_CC26X0_CC13X0

#ifdef CONTIKI_TARGET_CC26X0_CC13X0
#include "batmon-sensor.h"
//extern coap_resource_t res_batmon;
#endif






/*Definiciones de metodos del recurso*/
static void res_get_handler(coap_message_t *request, coap_message_t *response, uint8_t *buffer, uint16_t preferred_size, int32_t *offset);
static void res_periodic_handler(void);

#define MAX_AGE      60
#define INTERVAL_MIN 5
#define INTERVAL_MAX (MAX_AGE - 1)
#define CHANGE       1
#define TIEMPO 10

static int32_t volt;

#ifdef CONTIKI_TARGET_CC26X0_CC13X0
PERIODIC_RESOURCE(res_batmon,                             /*macro para definir un recurso periodico: el struct de name res_voltaje incluye que es periodico */
         "title=\"Voltaje\";rt=\"Voltaje\";obs",        /*String que se devuelve con GET /.well-known/core> da informacion del curso*/
         res_get_handler,
         NULL,
         NULL,
         NULL,
         TIEMPO,  /*Cada cuanto se realiza la medicion periodica*/
         res_periodic_handler);
#else
PERIODIC_RESOURCE(res_cooja,                             /*macro para definir un recurso periodico: el struct de name res_voltaje incluye que es periodico */
         "title=\"Voltaje\";rt=\"Voltaje\";obs",        /*String que se devuelve con GET /.well-known/core> da informacion del curso*/
         res_get_handler,
         NULL,
         NULL,
         NULL,
         TIEMPO,  /*Cada cuanto se realiza la medicion periodica*/
         res_periodic_handler);
#endif

static void
res_get_handler(coap_message_t *request, coap_message_t *response, uint8_t *buffer, uint16_t preferred_size, int32_t *offset)
{
  /*
   * For minimal complexity, request query and options should be ignored for GET on observable resources.
   * Otherwise the requests must be stored with the observer list and passed by coap_notify_observers().
   * This would be a TODO in the corresponding files in contiki/apps/erbium/!
   */

  int temperature = temperature_sensor.value(0);

  unsigned int accept = -1;
  coap_get_header_accept(request, &accept);

  if(accept == -1 || accept == TEXT_PLAIN) {
    coap_set_header_content_format(response, TEXT_PLAIN);
    snprintf((char *)buffer, COAP_MAX_CHUNK_SIZE, "%d", volt);

    coap_set_payload(response, (uint8_t *)buffer, strlen((char *)buffer));
  } else if(accept == APPLICATION_JSON) {
    coap_set_header_content_format(response, APPLICATION_JSON);
    snprintf((char *)buffer, COAP_MAX_CHUNK_SIZE, "{'temperature':%d}", volt);

    coap_set_payload(response, buffer, strlen((char *)buffer));
  } else {
    coap_set_status_code(response, NOT_ACCEPTABLE_4_06);
    const char *msg = "Supporting content-types text/plain and application/json";
    coap_set_payload(response, msg, strlen(msg));
  }

  coap_set_header_max_age(response, MAX_AGE);

  /* The coap_subscription_handler() will be called for observable resources by the coap_framework. */
}

/*
 * Additionally, a handler function named [resource name]_handler must be implemented for each PERIODIC_RESOURCE.
 * It will be called by the coap_manager process with the defined period.
 */
static void
res_periodic_handler()
{
    #ifdef CONTIKI_TARGET_CC26X0_CC13X0
    volt = (batmon_sensor.value(BATMON_SENSOR_TYPE_VOLT) * 125) >> 5; //DEJO EN mV
        /* Notify the registered observers which will trigger the res_get_handler to create the response. */
    coap_notify_observers(&res_volt);   /*Recorre la lista de suscriptores y notifica el nuevo valor*/
    #else
    volt = 3312;
    coap_notify_observers(&res_cooja);
    #endif
    
  }

