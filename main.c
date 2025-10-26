#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "lwip/tcp.h"

// Wi-Fi credentials
#define WIFI_SSID "YourNetwork"
#define WIFI_PASS "YourPassword"

// Remote server info
#define SERVER_IP "192.168.1.100"  // Replace with your PC's IP
#define SERVER_PORT 5000

static struct tcp_pcb *tcp_client_pcb = NULL;

// Callback for when the connection is established
static err_t tcp_client_connected(void *arg, struct tcp_pcb *tpcb, err_t err) {
    if (err != ERR_OK) {
        printf("Connection failed: %d\n", err);
        return err;
    }

    const char *msg = "Hello from Pico W!\n";
    tcp_write(tpcb, msg, strlen(msg), TCP_WRITE_FLAG_COPY);
    tcp_output(tpcb);
    printf("Message sent!\n");

    return ERR_OK;
}

int main(void)
{
  stdio_usb_init();
  int cyw43_init_code = cyw43_arch_init();

  if (cyw43_init_code != 0) {
    printf("WiFi init failed %d \n", cyw43_init_code);
    return -1;
  }

  // Station mode enables connections to be made to other WiFi access points
  cyw43_arch_enable_sta_mode();

  if (cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID, WIFI_PASS, CYW43_AUTH_WPA2_AES_PSK, 30000)) {
    printf("WiFi connect failed\n");
    return -1;
  }

  while (true)
  {
    printf("Hello from picoland!\n");

    // Create TCP connection
    ip_addr_t server_addr;
    ip4addr_aton(SERVER_IP, &server_addr);

    tcp_client_pcb = tcp_new_ip_type(IPADDR_TYPE_V4);
    tcp_connect(tcp_client_pcb, &server_addr, SERVER_PORT, tcp_client_connected);

    sleep_ms(3000);
  }

  return 0;
}


#include "pico/cyw43_arch.h"
cyw43_arch_init();
cyw43_arch_enable_sta_mode();
cyw43_arch_wifi_connect_timeout_ms("SSID", "PASSWORD", CYW43_AUTH_WPA2_AES_PSK, 30000);


