#ifndef EXTRACT_DATA_H
#define EXTRACT_DATA_H

/* Parses {"hum":xx, "temp":xx} (keys in any order, spaces/tabs/CR/LF allowed
   between tokens, integers with optional '-', signed 32-bit range).
   On success writes *tvalue (temp) and *hvalue (hum) and returns 1.
   On failure writes 0 to both and returns 0.
   If tvalue or hvalue is NULL nothing can be written and it returns 0. */
int extract_data(char *, int *, int *);

#endif
