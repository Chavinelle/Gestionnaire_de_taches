#include "taskman.h"

int	ft_task_done(t_list *list, int id)
{
	int	i;

	i = 0;
	while (i < list->count)
	{
		if (list->tasks[i].id == id)
		{
			list->tasks[i].done = 1;
			return (0);
		}
		i++;
	}
	return (-1);
}
