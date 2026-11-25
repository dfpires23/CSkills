#ifndef ARQCP_GET_STEP_EVENT_H
#define ARQCP_GET_STEP_EVENT_H

/* The output pointers must be distinct. Returns 1 on success. On error, sets any available outputs to zero and returns 0. */
int get_step_event(int *steps, int n, int index, short int *tindex, short int *penalty);

#endif
