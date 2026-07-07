#ifndef IO_H
#define IO_H

#include <stdio.h>
#include "adc.h"

/* Open binary file */
FILE *openBinaryFile(const char *filename);

/* Read file header */
int readHeader(FILE *fp, FileHeader *header);

/* Read all ADC records */
int readRecords(FILE *fp, ADCSample *records, uint32_t count);

/* Close file */
void closeBinaryFile(FILE *fp);

/* Write analysis results to a text file */
void writeResults(const char *filename,
                  const FileHeader *header,
                  const ADCSample records[]);

#endif