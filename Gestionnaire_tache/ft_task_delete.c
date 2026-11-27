#include <stdlib.h>
#include <string.h>
#include "taskman.h"

int	ft_task_delete(t_list *list, int id)
{
	int	i;

	i = 0;
	while (i < list->count)
	{
		if (list->tasks[i].id == id)
		{
			free(list->tasks[i].title);
			memmove(&list->tasks[i], &list->tasks[i + 1],
				sizeof(t_task) * (list->count - i - 1));
			list->count--;
			return (0);
		}
		i++;
	}
	return (-1);
}
