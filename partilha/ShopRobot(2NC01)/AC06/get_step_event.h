#ifndef GET_STEP_EVENT_H
#define GET_STEP_EVENT_H

/* Reads steps[index] and splits it: *tindex = upper 16 bits (event table
   index), *penalty = lower 16 bits (as a signed short, so 0xFFFF is -1).
   n is the length of the array (16 for a step event table, but any n > 0
   works). Returns 1 on success. Returns 0 on failure (index < 0, index >= n, n
   <= 0, or steps, tindex or penalty NULL); on failure *tindex and *penalty are
   set to 0 (the ones that are not NULL). The array is never changed. */
int get_step_event(int *, int, int, short int *, short int *);

#endif
