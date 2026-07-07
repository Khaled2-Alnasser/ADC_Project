#include <stdio.h>
#include "io.h"
#include "stats.h"

/* Open binary file */
FILE *openBinaryFile(const char *filename)
{
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        printf("ERROR: Cannot open %s\n", filename);
        return NULL;
    }

    return fp;
}

/* Read the 24-byte header */
int readHeader(FILE *fp, FileHeader *header)
{
    size_t itemsRead;

    itemsRead = fread(header, sizeof(FileHeader), 1, fp);

    if (itemsRead != 1)
    {
        printf("ERROR: Unable to read file header.\n");
        return 0;
    }

    return 1;
}

/* Read all ADC records */
int readRecords(FILE *fp, ADCSample *records, uint32_t count)
{
    size_t itemsRead;

    itemsRead = fread(records,
                      sizeof(ADCSample),
                      count,
                      fp);

    if (itemsRead != count)
    {
        printf("ERROR: Unable to read ADC records.\n");
        return 0;
    }

    return 1;
}

/* Close file */
void closeBinaryFile(FILE *fp)
{
    if (fp != NULL)
    {
        fclose(fp);
    }
}

void writeResults(const char *filename,
                  const FileHeader *header,
                  const ADCSample records[])
{
    FILE *fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Unable to create results file.\n");
        return;
    }

    fprintf(fp, "=========================================\n");
    fprintf(fp, "ADC SENSOR DATA ANALYSIS REPORT\n");
    fprintf(fp, "=========================================\n\n");

    fprintf(fp, "Header Information\n");
    fprintf(fp, "----------------------------\n");
    fprintf(fp, "Magic Number : 0x%X\n", header->magic);
    fprintf(fp, "Version      : %u\n", header->version);
    fprintf(fp, "Channels     : %u\n", header->channel_count);
    fprintf(fp, "Records      : %u\n", header->record_count);
    fprintf(fp, "Sample Rate  : %u Hz\n\n", header->sample_rate);

    fprintf(fp, "Channel Statistics\n");
    fprintf(fp, "=============================\n\n");

    for (uint8_t channel = 0; channel < header->channel_count; channel++)
    {
        fprintf(fp, "Channel %u\n", channel);

        fprintf(fp, "Mean Voltage : %.3f V\n",
                calculateMean(records, header->record_count, channel));

        fprintf(fp, "Minimum      : %.3f V\n",
                calculateMinimum(records, header->record_count, channel));

        fprintf(fp, "Maximum      : %.3f V\n",
                calculateMaximum(records, header->record_count, channel));

        fprintf(fp, "RMS          : %.3f V\n",
                calculateRMS(records, header->record_count, channel));

        fprintf(fp, "Std Dev      : %.3f V\n\n",
                calculateStandardDeviation(records, header->record_count, channel));
    }

    fprintf(fp, "\n");
    fprintf(fp, "=========================================\n");
    fprintf(fp, "FAULT REPORT\n");
    fprintf(fp, "=========================================\n");

    int faultFound = 0;

    for (uint32_t i = 0; i < header->record_count; i++)
    {
        float voltage =
            (records[i].raw_value / 4095.0f) * 3.3f;

        if (voltage > 3.0f)
        {
            fprintf(fp,
                    "Record %u Channel %u : Over Voltage (%.3f V)\n",
                    i,
                    records[i].channel_id,
                    voltage);

            faultFound = 1;
        }

        if (voltage < 0.3f)
        {
            fprintf(fp,
                    "Record %u Channel %u : Under Voltage (%.3f V)\n",
                    i,
                    records[i].channel_id,
                    voltage);

            faultFound = 1;
        }

        if (records[i].status_flags != 0)
        {
            fprintf(fp,
                    "Record %u Channel %u : Status Flag = %u\n",
                    i,
                    records[i].channel_id,
                    records[i].status_flags);

            faultFound = 1;
        }
    }

    if (!faultFound)
    {
        fprintf(fp, "No faults detected.\n");
    }

    fprintf(fp, "\n");
    fprintf(fp, "=========================================\n");
    fprintf(fp, "SEQUENCE INTEGRITY CHECK\n");
    fprintf(fp, "=========================================\n");

    int gapFound = 0;

    for (uint32_t i = 1; i < header->record_count; i++)
    {
        if (records[i].sequence_number !=
            records[i - 1].sequence_number + 1)
        {
            fprintf(fp,
                    "Gap between %u and %u\n",
                    records[i - 1].sequence_number,
                    records[i].sequence_number);

            gapFound = 1;
        }
    }

    if (!gapFound)
    {
        fprintf(fp,
                "Sequence numbers are continuous.\n");
    }

    fclose(fp);

    printf("Results written to results.txt\n");
}