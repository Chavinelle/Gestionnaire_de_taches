#ifndef TASKMAN_H
# define TASKMAN_H

typedef struct s_task
{
	int		id;
	char	*title;
	int		priority;
	int		done;
}	t_task;

typedef struct s_list
{
	t_task	*tasks;
	int		count;
	int		capacity;
	int		next_id;
}	t_list;

int		ft_parse_int(const char *s, int *out);
void	ft_list_init(t_list *list);
int		ft_task_add(t_list *list, const char *title, int priority);
int		ft_task_done(t_list *list, int id);
int		ft_task_delete(t_list *list, int id);
void	ft_task_list(const t_list *list);
void	ft_list_free(t_list *list);

#endif
