#include "contiki.h"
#include "random.h"
#include "net/netstack.h"
#include "net/ipv6/simple-udp.h"
#include "dev/leds.h"
#include "sys/node-id.h"
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
//#include "laboratorios_rsi/Lab_2/Tarea2/auto-start.h"

#include "sys/log.h"
#define LOG_MODULE "App"
#define LOG_LEVEL LOG_LEVEL_INFO

#define WITH_SERVER_REPLY  1
#define UDP_PORT     5678

#define SEND_INTERVAL      (10 * CLOCK_SECOND)

static struct simple_udp_connection udp_conn;

static uip_ipaddr_t server_ipaddr;
/*---------------------------------------------------------------------------*/
PROCESS(udp_client_process, "UDP client");
AUTOSTART_PROCESSES(&udp_client_process);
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

//    leds_toggle(LEDS_RED);
//  LOG_INFO("Received message '%.*s' from ", datalen, (char *) data);
  //LOG_INFO_6ADDR(sender_addr);
  // Si todos los indicies de los arreglos (u8 y u16) de server_ipaddr y ones_addr coinciden, eq = 1
  //Si es la primera vez que se recibe un mensaje, guardar la IP del servidor
#if LLSEC802154_CONF_ENABLED
 // LOG_INFO_(" LLSEC LV:%d", uipbuf_get_attr(UIPBUF_ATTR_LLSEC_LEVEL));
#endif
  //LOG_INFO_("\n");
}
/*---------------------------------------------------------------------------*/
PROCESS_THREAD(udp_client_process, ev, data)
{
  static struct etimer periodic_timer;
  static char str[250];

  // Declarar la dirección IP del servidor
  //uip_ipaddr_t server_ipaddr;

  PROCESS_BEGIN();

  /* Initialize UDP connection */
  simple_udp_register(&udp_conn, UDP_PORT, NULL, UDP_PORT, udp_rx_callback);
  uip_ip6addr(&server_ipaddr, 0xfd00, 0, 0, 0, 0x212, 0x4b00, 0xd2e, 0x2707);
//fd00::212:4b00:d2e:2707
  //LOG_INFO("Se configuro la ip del server");
    /* Initialize NodeId identification */
    node_id_init();

  // Asignar la dirección IPv6 del servidor
  //uip_ip6addr(&server_ipaddr, 0xfe80, 0, 0, 0, 0x0201, 0x0001, 0x0001, 0x0001); // IP de ejemplo

  etimer_set(&periodic_timer, random_rand() % SEND_INTERVAL);
  while(1) {
    PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&periodic_timer));

    //LOG_INFO("Sending message to server (IP: ");
    //LOG_INFO_6ADDR(&server_ipaddr);
    //LOG_INFO_(")\n");

    snprintf(str, sizeof(str), "Hola, mando saludos cordiales desde el nodo de numero %x ! Tengo que alargar el mensaje para que deba fragmentarse, asi que estoy poniendo relleno xd. Un abrazo fuerte", node_id);
    simple_udp_sendto(&udp_conn, str, strlen(str), &server_ipaddr);
      //  leds_toggle(LEDS_GREEN);

    /* Add some jitter */
    etimer_set(&periodic_timer, SEND_INTERVAL
       - CLOCK_SECOND + (random_rand() % (5 * CLOCK_SECOND)));
  }

  PROCESS_END();
}
