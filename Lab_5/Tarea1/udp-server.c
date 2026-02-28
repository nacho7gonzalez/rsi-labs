#include "contiki.h"
#include "random.h"
#include "net/netstack.h"
#include "net/ipv6/simple-udp.h"
#include "dev/leds.h"
#include "sys/node-id.h"
#include <stdint.h>
#include <inttypes.h>

//#include "laboratorios_rsi/Lab_2/Tarea2/auto-start.h"

#include "sys/log.h"
#define LOG_MODULE "App"
#define LOG_LEVEL LOG_LEVEL_INFO

#define WITH_SERVER_REPLY  1
#define UDP_PORT	5678

#define SEND_INTERVAL		  (10 * CLOCK_SECOND)

static struct simple_udp_connection udp_conn;

/*---------------------------------------------------------------------------*/
PROCESS(udp_server, "UDP server");
AUTOSTART_PROCESSES(&udp_server);
/*---------------------------------------------------------------------------*/
static void
udp_rx_callback(struct simple_udp_connection *c,    //Funcion que se llama cada vez que se recibe data
         const uip_ipaddr_t *sender_addr,
         uint16_t sender_port,
         const uip_ipaddr_t *receiver_addr,
         uint16_t receiver_port,
         const uint8_t *data,
         uint16_t datalen){

          static char str[36];

          leds_toggle(LEDS_RED);

          // Imprime mensaje recibido
          LOG_INFO("HOLA RECIBI ALGO XdDDD: '%.*s'", datalen, (char *) data); 

          // Prepara respuesta
          snprintf(str, sizeof(str), "ME LLEGO EL MENSAJE FIERA.");

          // Envía respuesta al nodo que envió el mensaje
          simple_udp_sendto(&udp_conn, str, strlen(str), sender_addr);
         }

/*---------------------------------------------------------------------------*/
PROCESS_THREAD(udp_server, ev, data)
{
 // static struct etimer periodic_timer;
  static char str[36];
  static radio_value_t ch_num;
  uip_ipaddr_t dest_ipaddr;

  PROCESS_BEGIN();


  /* Initialize UDP connection */
  simple_udp_register(&udp_conn, UDP_PORT, NULL, UDP_PORT, udp_rx_callback);

	/* Initialize NodeId identification */
  node_id_init();

  NETSTACK_RADIO.set_value(RADIO_PARAM_CHANNEL, 15);

  NETSTACK_RADIO.get_value(RADIO_PARAM_CHANNEL,&ch_num);
  LOG_INFO("RF_CHANNEL: %d\n", ch_num);

  uip_create_linklocal_allnodes_mcast(&dest_ipaddr);

  snprintf(str, sizeof(str), "HOLA SOY EL ADMIN DEL SERVER %d.", ch_num);


  LOG_INFO("Sending multicast (IP: ");
  LOG_INFO_6ADDR(&dest_ipaddr);
  LOG_INFO_(")\n");
  leds_toggle(LEDS_GREEN);

  simple_udp_sendto(&udp_conn, str, strlen(str), &dest_ipaddr);  //Envia el mensaje a la direccion multicast
  while(1) {
    PROCESS_WAIT_EVENT();
  }

  PROCESS_END();
}
/*---------------------------------------------------------------------------*/
