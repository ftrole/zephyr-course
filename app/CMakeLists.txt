cmake_minimum_required(VERSION 3.20.0)

list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
list(APPEND DTS_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
find_package(Zephyr REQUIRED)
project(my_zephyr_app)

target_sources(app PRIVATE src/main.cpp)
if(CONFIG_LED_SENSOR)
  target_sources(app PRIVATE ../drivers/led_sensor/led_sensor.c)
  target_include_directories(app PRIVATE ../drivers/led_sensor)
endif()
