#ifndef DECRYPT_DATA_H
#define DECRYPT_DATA_H

/* Undoes encrypt_data: Caesar cipher on the characters '!' (33) to 'z' (122),
   90 characters, the shift wraps around inside this range (key is reduced
   modulo 90).
   Returns 1 on success. Returns 0 on failure (a character outside the range,
   or NULL in/out) and sets out to the empty string (unless out is NULL).
   out must be a different buffer from in, with room for strlen(in) + 1. */
int decrypt_data(char *, unsigned int, char *);

#endif
