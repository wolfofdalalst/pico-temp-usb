cmake_minimum_required(VERSION 3.13)

include (pico_sdk_import.cmake)

project(temp_usb C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(temp_usb
    main.c
)

target_link_libraries(temp_usb
    pico_stdlib
    hardware_adc
)

pico_enable_stdio_usb(temp_usb 1)
pico_enable_stdio_uart(temp_usb 0)

pico_add_extra_outputs(temp_usb)