#include "contiki.h"
#include "coap-engine.h"
#include "timestamp.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// GET
static void res_time_get_handler(coap_message_t *request,
								 coap_message_t *response,
								 uint8_t *buffer,
								 uint16_t preferred_size,
								 int32_t *offset)
{
	unsigned long t = timestamp_get();
	int len = sprintf((char *)buffer, "%lu", t);
	coap_set_payload(response, buffer, len);
}

// PUT
static void res_time_put_handler(coap_message_t *request,
                                 coap_message_t *response,
                                 uint8_t *buffer,
                                 uint16_t preferred_size,
                                 int32_t *offset)
{
	size_t len = 0;
	const uint8_t *payload;
	len = coap_get_payload(request, &payload);

	if(len > 0){
		char str[len + 1];
		memcpy(str, payload, len);
		str[len] = '\0';
		unsigned long new_time = strtoul(str, NULL, 10);
		timestamp_set(new_time);
		const char *msg = "Time updated";
		coap_set_payload(response, msg, strlen(msg));
	}else{
		const char *msg = "Empty payload";
		coap_set_payload(response, msg, strlen(msg));
	}
}


// node/time
RESOURCE(res_node_time, "title=\"node\";rt=\"time\";obs", res_time_get_handler, NULL, res_time_put_handler, NULL);
