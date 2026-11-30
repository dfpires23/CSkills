#ifndef INSERT_STEP_EVENT_H
#define INSERT_STEP_EVENT_H

/* Stores one step event in steps[*index] and moves *index to the next free
   entry. The entry is a 32-bit int: tindex (event table index) in the upper
   16 bits and penalty in the lower 16 bits.
   n is the length of the array (16 for a step event table, but any n > 0
   works). Returns 1 on success. Returns 0 (and changes nothing) if there is no
   room
   (*index < 0 or *index >= n), if n <= 0, or if steps or index is NULL. */
int insert_step_event(int *, int, int *, short int, short int);

#endif
