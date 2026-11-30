#ifndef GET_RND_VALUE_H
#define GET_RND_VALUE_H

/* Reads the cycle counter (rdcycle) and returns its 4 least significant
   bits: a value from 0 to 15. It takes no arguments and cannot fail. */
unsigned char get_rnd_value(void);

#endif
