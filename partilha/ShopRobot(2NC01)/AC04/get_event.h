#ifndef GET_EVENT_H
#define GET_EVENT_H

/* Returns the string pointer stored in table[index].
   n is the length of the table (1 to TABLE_SIZE).
   Returns NULL if index is not between 0 and n - 1, if n is not between 1
   and TABLE_SIZE, or if table is NULL. An entry that was never filled is
   NULL, so it also returns NULL. The table is not changed. */
char *get_event(char **, int, int);

#endif
