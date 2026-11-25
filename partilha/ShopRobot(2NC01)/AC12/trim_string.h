#ifndef TRIM_STRING_H
#define TRIM_STRING_H

/* Removes leading and trailing spaces and reduces runs of spaces to one.
   Works in place. Only the space character (ASCII 32) is removed.
   Returns the number of spaces removed (0 if str is NULL). */
int trim_string(char *);

#endif
