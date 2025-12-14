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
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()

# WiFi details.
set(WIFI_SSID $ENV{WIFI_SSID})
set(WIFI_PASSWORD $ENV{WIFI_PASSWORD})


# ====================================================================================
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

set(PROJECT_NAME InitDemo)
project(InitDemo C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(${PROJECT_NAME} src/Init.cpp)
add_subdirectory("src")


# ##############################
# # Load in external library via git.
# ##############################

# # Load in the CMake "FetchContent" library to download, build, and install from
# # git.
# include(FetchContent)

# # Set variables for Mosquito.
# set(WITH_TLS FALSE CACHE INTERNAL "Disable TLS / SSL support")
# set(WITH_THREADING FALSE CACHE INTERNAL "Disable multithread support for Mosquito")
# set(XSLTPROC FALSE CACHE INTERNAL "Disabling whatever this is")

# # Grab Mosquito, the MQTT library being used.
# FetchContent_Declare(
#     mosquito
#     GIT_REPOSITORY https://github.com/eclipse-mosquitto/mosquitto.git
#     GIT_TAG        v2.0.22
# )

# # Expose the library to CMake (to be added in included libraries below)
# FetchContent_MakeAvailable(mosquito)


##############################
# Set up PICO basics.
##############################
pico_set_program_name(${PROJECT_NAME} "Init")
pico_set_program_version(${PROJECT_NAME} "0.1")

# Generate PIO header
pico_generate_pio_header(${PROJECT_NAME} ${CMAKE_CURRENT_LIST_DIR}/blink.pio)

# # Modify the below lines to enable/disable output over UART/USB
# pico_enable_stdio_uart(Init 1)
pico_enable_stdio_usb(${PROJECT_NAME} 1)

# Add the standard library to the build
target_link_libraries(${PROJECT_NAME}
        pico_stdlib
        )

# Add the standard include files to the build
target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        src/
)

# Add any user requested libraries
target_link_libraries(${PROJECT_NAME} 
        hardware_spi
        hardware_adc
        pico_cyw43_arch_lwip_threadsafe_background
        pico_lwip_mqtt
        pico_mbedtls
        pico_lwip_mbedtls
        # hardware_i2c
        # hardware_dma
        # hardware_pio
        # hardware_interp
        # hardware_timer
        # hardware_watchdog
        # hardware_clocks
        )

pico_add_extra_outputs(${PROJECT_NAME})