#include "adc.h"

/*
 * Convert a 12-bit ADC value (0-4095)
 * into voltage (0-3.3V)
 */
float adcToVoltage(uint16_t rawValue)
{
    return (rawValue / 4095.0f) * 3.3f;
}