/* shell.c
 * liblinks-shell.so: runs a command by the shell
 * This file is a part of the Links program, released under GPL.
 */

#include <stdlib.h>

int links_system(const char *command)
{
	return system(command);
}
