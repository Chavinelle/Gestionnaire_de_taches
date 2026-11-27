#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include "taskman.h"

int	ft_parse_int(const char *s, int *out)
{
	char	*end;
	long	val;

	if (!s || !out || s[0] < '0' || s[0] > '9')
		return (-1);
	errno = 0;
	val = strtol(s, &end, 10);
	if (errno == ERANGE || *end != '\0' || val > INT_MAX)
		return (-1);
	*out = (int)val;
	return (0);
}
