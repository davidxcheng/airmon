cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

# Project name does not matter unless the
# variable PROJECT_NAME is referenced downstream
project(airmon_project)

pico_sdk_init()

# First arg dictates name of executable being created
add_executable(airmon main.c)

target_link_libraries(airmon
  pico_stdlib
  pico_cyw43_arch_lwip_threadsafe_background
)

# Enable output
pico_enable_stdio_usb(airmon ENABLED)    # Enable USB serial output
pico_enable_stdio_uart(airmon 0)   # Disable UART

# Generate .uf2 file for flashing
pico_add_extra_outputs(airmon)
