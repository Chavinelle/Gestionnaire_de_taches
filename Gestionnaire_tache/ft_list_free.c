#include <stdlib.h>
#include "taskman.h"

void	ft_list_free(t_list *list)
{
	int	i;

	i = 0;
	while (i < list->count)
	{
		free(list->tasks[i].title);
		i++;
	}
	free(list->tasks);
	list->tasks = NULL;
	list->count = 0;
	list->capacity = 0;
}
