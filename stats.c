#include "stats.h"
#include <stdio.h>
#include <math.h>

float calculateVoltage(uint16_t rawValue)
{
    return (rawValue / 4095.0f) * 3.3f;
}

float calculateMean(const ADCSample records[], uint32_t count, uint8_t channel)
{
    float sum = 0.0f;
    uint32_t total = 0;

    for (uint32_t i = 0; i < count; i++)
    {
        if (records[i].channel_id == channel)
        {
            sum += calculateVoltage(records[i].raw_value);
            total++;
        }
    }

    if (total == 0)
        return 0.0f;

    return sum / total;
}

float calculateMinimum(const ADCSample records[], uint32_t count, uint8_t channel)
{
    float min = 3.3f;

    for (uint32_t i = 0; i < count; i++)
    {
        if (records[i].channel_id == channel)
        {
            float voltage = calculateVoltage(records[i].raw_value);

            if (voltage < min)
                min = voltage;
        }
    }

    return min;
}

float calculateMaximum(const ADCSample records[], uint32_t count, uint8_t channel)
{
    float max = 0.0f;

    for (uint32_t i = 0; i < count; i++)
    {
        if (records[i].channel_id == channel)
        {
            float voltage = calculateVoltage(records[i].raw_value);

            if (voltage > max)
                max = voltage;
        }
    }

    return max;
}

float calculateRMS(const ADCSample records[], uint32_t count, uint8_t channel)
{
    float sum = 0.0f;
    uint32_t total = 0;

    for (uint32_t i = 0; i < count; i++)
    {
        if (records[i].channel_id == channel)
        {
            float voltage = calculateVoltage(records[i].raw_value);

            sum += voltage * voltage;
            total++;
        }
    }

    if (total == 0)
        return 0.0f;

    return sqrtf(sum / total);
}

float calculateStandardDeviation(const ADCSample records[], uint32_t count, uint8_t channel)
{
    float mean = calculateMean(records, count, channel);

    float sum = 0.0f;
    uint32_t total = 0;

    for (uint32_t i = 0; i < count; i++)
    {
        if (records[i].channel_id == channel)
        {
            float voltage = calculateVoltage(records[i].raw_value);
            float diff = voltage - mean;

            sum += diff * diff;
            total++;
        }
    }

    if (total == 0)
        return 0.0f;

    return sqrtf(sum / total);
}

/* ---------- Fault Detection ---------- */

void detectFaults(const ADCSample records[], uint32_t count)
{
    printf("\n========================================\n");
    printf("FAULT DETECTION\n");
    printf("========================================\n");

    int faultFound = 0;

    for (uint32_t i = 0; i < count; i++)
    {
        float voltage = calculateVoltage(records[i].raw_value);

        if (voltage > 3.0f)
        {
            printf("Record %-5u Channel %u : Over Voltage (%.3f V)\n",
                   i,
                   records[i].channel_id,
                   voltage);
            faultFound = 1;
        }

        if (voltage < 0.3f)
        {
            printf("Record %-5u Channel %u : Under Voltage (%.3f V)\n",
                   i,
                   records[i].channel_id,
                   voltage);
            faultFound = 1;
        }

        if (records[i].status_flags != 0)
        {
            printf("Record %-5u Channel %u : Status Flag = %u\n",
                   i,
                   records[i].channel_id,
                   records[i].status_flags);
            faultFound = 1;
        }
    }

    if (!faultFound)
    {
        printf("No faults detected.\n");
    }
}

/* ---------- Sequence Check ---------- */

void checkSequenceNumbers(const ADCSample records[], uint32_t count)
{
    printf("\n========================================\n");
    printf("SEQUENCE CHECK\n");
    printf("========================================\n");

    int gapFound = 0;

    for (uint32_t i = 1; i < count; i++)
    {
        if (records[i].sequence_number != records[i - 1].sequence_number + 1)
        {
            printf("Gap detected between %u and %u\n",
                   records[i - 1].sequence_number,
                   records[i].sequence_number);

            gapFound = 1;
        }
    }

    if (!gapFound)
    {
        printf("Sequence numbers are continuous.\n");
    }
}