cmake_minimum_required(VERSION 3.20)

project(ADC_Project C)

set(CMAKE_C_STANDARD 99)

add_executable(ADC_Project
        main.c
        adc.c
        io.c
        stats.c
        adc_new.h
        adc.h
        io.h
        stats.h
)