#include "contiki.h"
#include "random.h"
#include "net/netstack.h"
#include "net/ipv6/simple-udp.h"
#include "dev/leds.h"
#include "sys/node-id.h"
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include "dev/button-hal.h"
//#include "laboratorios_rsi/Lab_2/Tarea2/auto-start.h"

#include "sys/log.h"
#define LOG_MODULE "App"
#define LOG_LEVEL LOG_LEVEL_INFO
#define WITH_SERVER_REPLY  1
#define UDP_PORT     5678

#ifndef CHANNEL_5
#define CHANNEL_5
#define NETSTACK_RADIO_CHANNEL 15
#define IEEE802154_CONF_DEFAULT_CHANNEL 15
#endif

#define SEND_INTERVAL      (10 * CLOCK_SECOND)

static struct simple_udp_connection udp_conn;
static struct etimer start_delay;
static uip_ipaddr_t server_ipaddr;
typedef enum {ST_IDLE, COUNTING} state;


/*---------------------------------------------------------------------------*/
PROCESS(udp_client_process, "UDP client");
PROCESS(receptor_config, "IP Config");
AUTOSTART_PROCESSES(&udp_client_process, &receptor_config);

/*---------------------------------------------------------------------------*/

static void
udp_rx_callback(struct simple_udp_connection *c,
         const uip_ipaddr_t *sender_addr,
         uint16_t sender_port,
         const uip_ipaddr_t *receiver_addr,
         uint16_t receiver_port,
         const uint8_t *data,
         uint16_t datalen)
{

  leds_toggle(LEDS_RED);
  LOG_INFO("Received message '%.*s' from ", datalen, (char *) data);
  LOG_INFO_6ADDR(sender_addr);
  LOG_INFO("\n");
}
/*---------------------------------------------------------------------------*/
PROCESS_THREAD(udp_client_process, ev, data)
{
  static struct etimer periodic_timer;
  static char str[36];

  // Declarar la dirección IP del servidor

  PROCESS_BEGIN();

  /* Initialize UDP connection */
  simple_udp_register(&udp_conn, UDP_PORT, NULL, UDP_PORT, udp_rx_callback);
  uip_ip6addr(&server_ipaddr, 0xfd00, 0, 0, 0, 0x203, 3, 3, 3);

    /* Initialize NodeId identification */
  node_id_init();

  etimer_set(&start_delay, 60 * CLOCK_SECOND);  // Espera 20 segundos
  PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&start_delay));

  // Asignar la dirección IPv6 del servidor
  //uip_ip6addr(&server_ipaddr, 0xfe80, 0, 0, 0, 0x0201, 0x0001, 0x0001, 0x0001); // IP de ejemplo

  etimer_set(&periodic_timer, random_rand() % SEND_INTERVAL);



  while(1) {
    PROCESS_WAIT_EVENT();
    if(ev == PROCESS_EVENT_MSG){
      int valor = (int)(intptr_t)data;

      switch ( valor )
      {
      case 0:
        uip_ip6addr(&server_ipaddr, 0xfd00, 0, 0, 0, 0x203, 3, 3, 3);
        LOG_INFO("Se configuro enviar al nodo 3 \n");
        break;
      case 1:
        uip_ip6addr(&server_ipaddr, 0xfd00, 0, 0, 0, 0x201, 1, 1, 1);
        LOG_INFO("Se configuro enviar al nodo 1 \n");
        break;
      case 2:
        uip_ip6addr(&server_ipaddr, 0xfd00, 0, 0, 0, 0x202, 2, 2, 2);
        LOG_INFO("Se configuro enviar al nodo 2 \n");
        break;
      default:
        uip_ip6addr(&server_ipaddr, 0xfd00, 0, 0, 0, 0x203, 3, 3, 3);
        LOG_INFO("Se configuro enviar al nodo 3 \n");
        break;
      }
    }
    else if(etimer_expired(&periodic_timer)){
      LOG_INFO("Sending message to server (IP: ");
      LOG_INFO_6ADDR(&server_ipaddr);
      LOG_INFO_(")\n");

      snprintf(str, sizeof(str), "Hello from node %x!", node_id);
      simple_udp_sendto(&udp_conn, str, strlen(str), &server_ipaddr);
      leds_toggle(LEDS_GREEN);

      /* Add some jitter */
      etimer_set(&periodic_timer, SEND_INTERVAL
        - CLOCK_SECOND + (random_rand() % (2 * CLOCK_SECOND)));
    }
  }
  PROCESS_END();
}
/*---------------------------------------------------------------------------*/


PROCESS_THREAD(receptor_config, ev, data){

  static int n_boton = 0;
  static struct etimer timeout;
  
  static state current_state = ST_IDLE;

  PROCESS_BEGIN();

  while(1){
    PROCESS_WAIT_EVENT();
    if (ev == button_hal_press_event){
      n_boton = (n_boton + 1) % 3;
      LOG_INFO("Boton apretado \n");
        if(current_state == IDLE){
          current_state = COUNTING;
          etimer_set(&timeout, 5 * CLOCK_SECOND);
        }
    }
    else if (etimer_expired(&timeout)){
      current_state = ST_IDLE;
      process_post(&udp_client_process, PROCESS_EVENT_MSG, (void*)(intptr_t)n_boton);
      LOG_INFO("Se apreto el boton %d veces", n_boton);
      n_boton = 0;
    }
  }
  PROCESS_END();
}