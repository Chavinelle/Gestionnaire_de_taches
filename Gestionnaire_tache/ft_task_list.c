#include <stdio.h>
#include "taskman.h"

void	ft_task_list(const t_list *list)
{
	int				i;
	const t_task	*t;

	if (list->count == 0)
	{
		printf("Aucune tache\n");
		return ;
	}
	i = 0;
	while (i < list->count)
	{
		t = &list->tasks[i];
		printf("[%c] %d (P%d) %s\n", t->done ? 'x' : ' ',
			t->id, t->priority, t->title);
		i++;
	}
}
