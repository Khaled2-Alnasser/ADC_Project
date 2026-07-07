#ifndef STATS_H
#define STATS_H

#include "adc.h"

/* ADC conversion */
float calculateVoltage(uint16_t rawValue);

/* Statistical calculations */
float calculateMean(const ADCSample records[], uint32_t count, uint8_t channel);
float calculateMinimum(const ADCSample records[], uint32_t count, uint8_t channel);
float calculateMaximum(const ADCSample records[], uint32_t count, uint8_t channel);
float calculateRMS(const ADCSample records[], uint32_t count, uint8_t channel);
float calculateStandardDeviation(const ADCSample records[], uint32_t count, uint8_t channel);

/* Fault detection */
void detectFaults(const ADCSample records[], uint32_t count);

/* Sequence integrity */
void checkSequenceNumbers(const ADCSample records[], uint32_t count);

#endif