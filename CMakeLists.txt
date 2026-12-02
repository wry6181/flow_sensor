# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.1.0)
set(toolchainVersion 13_3_Rel1)
set(picotoolVersion 2.1.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(flow_sensor C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(flow_sensor
        flow_sensor.cpp
        src/flow_meter.cpp
        src/font7x9.cpp
        src/front_panel.cpp
        src/gpio_events.cpp
        src/menu.cpp
        src/rotary_encoder.cpp
        src/ssd1306.cpp
        )

pico_set_program_name(flow_sensor "flow_sensor")
pico_set_program_version(flow_sensor "0.1")

# Generate PIO header
pico_generate_pio_header(flow_sensor ${CMAKE_CURRENT_LIST_DIR}/blink.pio)

# Serial output is optional. By default the meter must run standalone from a
# plain USB charger: no USB host (PC) may be required at boot. Enable with
#   cmake -DFLOW_SENSOR_USB_STDIO=ON ..
# only when debugging over USB with a PC connected.
option(FLOW_SENSOR_USB_STDIO "Enable USB CDC serial debug output" OFF)
pico_enable_stdio_uart(flow_sensor 0)
if(FLOW_SENSOR_USB_STDIO)
    pico_enable_stdio_usb(flow_sensor 1)
    # Even when enabled, never wait for a USB host before running.
    target_compile_definitions(flow_sensor PRIVATE
            PICO_STDIO_USB_CONNECT_WAIT_TIMEOUT_MS=0
            )
else()
    pico_enable_stdio_usb(flow_sensor 0)
endif()

# Add the standard library to the build
target_link_libraries(flow_sensor
        pico_stdlib)

# Add the standard include files to the build
target_include_directories(flow_sensor PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/src
)

# Add any user requested libraries
target_link_libraries(flow_sensor 
        hardware_spi
        hardware_i2c
        hardware_dma
        hardware_pio
        hardware_interp
        hardware_timer
        hardware_watchdog
        hardware_clocks
        )

pico_add_extra_outputs(flow_sensor)

