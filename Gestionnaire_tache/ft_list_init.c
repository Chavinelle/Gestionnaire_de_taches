#include <stddef.h>
#include "taskman.h"

void	ft_list_init(t_list *list)
{
	list->tasks = NULL;
	list->count = 0;
	list->capacity = 0;
	list->next_id = 1;
}
