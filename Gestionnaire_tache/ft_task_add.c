#include <stdlib.h>
#include <string.h>
#include "taskman.h"

static int	grow_if_full(t_list *list)
{
	t_task	*tmp;
	int		new_cap;

	if (list->count < list->capacity)
		return (0);
	if (list->capacity == 0)
		new_cap = 4;
	else
		new_cap = list->capacity * 2;
	tmp = realloc(list->tasks, sizeof(t_task) * new_cap);
	if (!tmp)
		return (-1);
	list->tasks = tmp;
	list->capacity = new_cap;
	return (0);
}

int	ft_task_add(t_list *list, const char *title, int priority)
{
	char	*copy;
	t_task	*t;

	if (!list || !title || title[0] == '\0' || priority < 1 || priority > 3)
		return (-1);
	copy = strdup(title);
	if (!copy)
		return (-1);
	if (grow_if_full(list) == -1)
	{
		free(copy);
		return (-1);
	}
	t = &list->tasks[list->count];
	t->id = list->next_id;
	t->title = copy;
	t->priority = priority;
	t->done = 0;
	list->count++;
	list->next_id++;
	return (t->id);
}
