#ifndef MEDIAN_H
#define MEDIAN_H

/* Sorts vec ascending (using sort_array) and writes the median to *me.
   Odd length: middle element. Even length: mean of the two middle
   elements, truncated toward zero, computed without overflow.
   Returns 1 on success. Returns 0 on failure (length <= 0, NULL vec or
   NULL me); on failure *me is set to 0 (unless me is NULL). */
int median(int *, int, int *);

#endif
