#include <stdio.h>
#include "pico/stdlib.h"

int main(void)
{
  stdio_usb_init();

  while (true)
  {
    printf("Hello from picoland!\n");
    sleep_ms(3000);
  }

  return 0;
}
