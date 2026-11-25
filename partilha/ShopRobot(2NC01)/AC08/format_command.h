#ifndef ARQCP_FORMAT_COMMAND_H
#define ARQCP_FORMAT_COMMAND_H

/* Encodes "gth" with argument 0 or "sli" with an argument from 0 to 63. Returns 0 on error. */
char format_command(char *op, int arg);

#endif
