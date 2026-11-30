#ifndef ENCRYPT_DATA_H
#define ENCRYPT_DATA_H

/* Caesar cipher on the characters '!' (33) to 'z' (122): 90 characters, the
   shift wraps around inside this range (key is reduced modulo 90).
   Returns 1 on success. Returns 0 on failure (a character outside the range,
   or NULL in/out) and sets out to the empty string (unless out is NULL).
   out must be a different buffer from in, with room for strlen(in) + 1. */
int encrypt_data(char *, unsigned int, char *);

#endif
