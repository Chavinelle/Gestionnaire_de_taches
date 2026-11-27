#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "taskman.h"

static int	read_line(char **line, size_t *cap, size_t *len)
{
	int		c;
	char	*tmp;
	size_t	new_cap;

	*len = 0;
	c = fgetc(stdin);
	while (c != EOF)
	{
		if (*len + 2 > *cap)
		{
			new_cap = 128;
			if (*cap != 0)
				new_cap = *cap * 2;
			tmp = realloc(*line, new_cap);
			if (!tmp)
				return (-1);
			*line = tmp;
			*cap = new_cap;
		}
		(*line)[(*len)++] = (char)c;
		if (c == '\n')
			break ;
		c = fgetc(stdin);
	}
	if (*len == 0)
		return (-1);
	(*line)[*len] = '\0';
	return (0);
}

static char	*next_word(char **p)
{
	char	*start;

	while (**p == ' ' || **p == '\t')
		(*p)++;
	if (**p == '\0')
		return (NULL);
	start = *p;
	while (**p && **p != ' ' && **p != '\t')
		(*p)++;
	if (**p)
	{
		**p = '\0';
		(*p)++;
	}
	return (start);
}

static void	cmd_add(t_list *list, char *args)
{
	char	*word;
	int		prio;
	int		id;
	size_t	len;

	word = next_word(&args);
	if (!word)
	{
		fprintf(stderr, "Erreur : priorite manquante\n");
		return ;
	}
	if (ft_parse_int(word, &prio) == -1 || prio < 1 || prio > 3)
	{
		fprintf(stderr, "Erreur : priorite invalide (1 a 3)\n");
		return ;
	}
	while (*args == ' ' || *args == '\t')
		args++;
	len = strlen(args);
	while (len > 0 && (args[len - 1] == ' ' || args[len - 1] == '\t'))
		len--;
	args[len] = '\0';
	if (len == 0)
	{
		fprintf(stderr, "Erreur : titre manquant\n");
		return ;
	}
	id = ft_task_add(list, args, prio);
	if (id == -1)
	{
		fprintf(stderr, "Erreur : ajout impossible\n");
		return ;
	}
	printf("Tache %d ajoutee.\n", id);
}

static void	cmd_by_id(t_list *list, char *args, int del)
{
	char	*word;
	int		id;
	int		ret;

	word = next_word(&args);
	if (!word)
	{
		fprintf(stderr, "Erreur : identifiant manquant\n");
		return ;
	}
	if (ft_parse_int(word, &id) == -1)
	{
		fprintf(stderr, "Erreur : identifiant invalide\n");
		return ;
	}
	if (del)
		ret = ft_task_delete(list, id);
	else
		ret = ft_task_done(list, id);
	if (ret == -1)
	{
		fprintf(stderr, "Erreur : identifiant %d inconnu\n", id);
		return ;
	}
	if (del)
		printf("Tache %d supprimee.\n", id);
	else
		printf("Tache %d terminee.\n", id);
}

static int	handle_line(t_list *list, char *line)
{
	char	*cmd;

	cmd = next_word(&line);
	if (!cmd)
		return (0);
	if (strcmp(cmd, "quit") == 0)
		return (1);
	else if (strcmp(cmd, "list") == 0)
		ft_task_list(list);
	else if (strcmp(cmd, "add") == 0)
		cmd_add(list, line);
	else if (strcmp(cmd, "done") == 0)
		cmd_by_id(list, line, 0);
	else if (strcmp(cmd, "delete") == 0)
		cmd_by_id(list, line, 1);
	else
		fprintf(stderr, "Erreur : commande inconnue '%s'\n", cmd);
	return (0);
}

int	main(int argc, char **argv)
{
	t_list	list;
	char	*line;
	size_t	cap;
	size_t	n;

	if (argc > 1)
	{
		fprintf(stderr, "Usage : %s\n", argv[0]);
		return (1);
	}
	ft_list_init(&list);
	line = NULL;
	cap = 0;
	while (1)
	{
		printf("> ");
		fflush(stdout);
		if (read_line(&line, &cap, &n) == -1)
			break ;
		while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r'))
			line[--n] = '\0';
		if (handle_line(&list, line))
			break ;
	}
	free(line);
	ft_list_free(&list);
	return (0);
}
