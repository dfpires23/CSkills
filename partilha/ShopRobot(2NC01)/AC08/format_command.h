#ifndef FORMAT_COMMAND_H
#define FORMAT_COMMAND_H

/* Builds the byte of a Raspberry Pi Pico command: 2 command bits (bits 7-6)
   and 6 argument bits (bits 5-0).
   op "gth" (arg must be 0): returns 0x40.
   op "sli": arg is the LED bits (bit 0 RB, 1 RS, 2 GB, 3 GS, 4 YB), from 0 to
   31; returns 0x80 + arg. Returns 0 on failure (unknown op, op with extra or
   missing letters, wrong arg, op NULL). Note: the byte is 128..159 for sli, so
   store the result in an unsigned char. */
char format_command(char *, int);

#endif
