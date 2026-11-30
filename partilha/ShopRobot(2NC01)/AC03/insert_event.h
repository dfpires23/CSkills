#ifndef INSERT_EVENT_H
#define INSERT_EVENT_H

/* Stores the event pointer (it is not copied) in table[*index] and moves
   *index to the next free entry.
   n is the length of the table (1 to TABLE_SIZE).
   Returns 1 on success. Returns 0 (and changes nothing) if there is no room
   (*index < 0 or *index >= n), if n is not between 1 and TABLE_SIZE, or if
   table, index or event is NULL. */
int insert_event(char **table, int n, int *, char *);

#endif
