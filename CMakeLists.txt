cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(eviate_ble_sensor)

target_sources(app PRIVATE src/main.c src/sensor_sim.c src/nus_service.c)
