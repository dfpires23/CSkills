#ifndef ARQCP_INSERT_STEP_EVENT_H
#define ARQCP_INSERT_STEP_EVENT_H

/* Inserts at steps[*index] and advances the index. Returns 1 on success or 0 on error. */
int insert_step_event(int *steps, int n, int *index, short int tindex, short int penalty);

#endif
