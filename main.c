#include <stdio.h>
#include <stdlib.h>

#include "adc.h"
#include "io.h"
#include "stats.h"

int main(void)
{
    FILE *fp;
    FileHeader header;
    ADCSample *records;

    printf("Opening Binary File...\n\n");

    fp = openBinaryFile("adc_sensor_log.bin");

    if (fp == NULL)
    {
        return 1;
    }

    if (!readHeader(fp, &header))
    {
        closeBinaryFile(fp);
        return 1;
    }

    printf("Header Read Successfully.\n");

    /* Allocate memory for all records */
    records = (ADCSample *)malloc(header.record_count * sizeof(ADCSample));

    if (records == NULL)
    {
        printf("Memory Allocation Failed!\n");
        closeBinaryFile(fp);
        return 1;
    }

    printf("Memory Allocated Successfully.\n");

    /* Read all records */
    if (!readRecords(fp, records, header.record_count))
    {
        free(records);
        closeBinaryFile(fp);
        return 1;
    }

    printf("Successfully Read %u Records.\n\n", header.record_count);

    printf("========================================\n");
    printf("CHANNEL STATISTICS\n");
    printf("========================================\n\n");

    for (uint8_t channel = 0;
     channel < header.channel_count;
     channel++)
    {
        printf("Channel %d\n", channel);

        printf("Mean Voltage : %.3f V\n",
               calculateMean(records, header.record_count, channel));

        printf("Minimum      : %.3f V\n",
               calculateMinimum(records, header.record_count, channel));

        printf("Maximum      : %.3f V\n",
               calculateMaximum(records, header.record_count, channel));

        printf("RMS          : %.3f V\n",
               calculateRMS(records, header.record_count, channel));

        printf("Std Dev      : %.3f V\n\n",
               calculateStandardDeviation(records, header.record_count, channel));
    }

    detectFaults(records, header.record_count);

    checkSequenceNumbers(records, header.record_count);

    writeResults("results.txt", &header, records);

    free(records);

    closeBinaryFile(fp);

    return 0;
}