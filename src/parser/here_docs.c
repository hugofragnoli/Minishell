/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_docs.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/15 16:30:05 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 12:27:20 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Go through t_cmd->redir_in to find here_docs and create/fill them
replace here_doc token value -> to unlink() file later */
void	manage_here_docs(t_token *token)
{
	t_redir	*lst_in;

	while (token)
	{
		if (token->type == CMD && token->cmd && token->cmd->redir)
		{
			lst_in = token->cmd->redir;
			while (lst_in)
			{
				if (lst_in->redir == HERE_DOC)
					init_here_doc_fill(lst_in);
				if (g_signal == 130)
					break ;
				lst_in = lst_in->next;
			}
		}
		token = token->next;
	}
}

/* main here_doc logic */
void	init_here_doc_fill(t_redir *node)
{
	char	file_name[50];
	int		fd;

	get_random_filename(file_name);
	fd = open(file_name, O_CREAT | O_WRONLY, 0644);
	if (fd < 0)
		return ;
	fill_here_doc(fd, node->value);
	free(node->value);
	node->value = ft_strdup(file_name);
	close(fd);
}

static int	is_delim(char *line, char *delim, int cmp_len)
{
	if (!ft_strncmp(line, delim, cmp_len) && line[cmp_len] == '\0')
		return (1);
	return (0);
}

static void	heredoc_loop(int fd, char *delim, int cmp_len)
{
	char	*cur_line;

	write(1, "heredoc> ", 10);
	cur_line = get_next_line(0);
	while (cur_line != NULL)
	{
		if (g_signal == 130)
		{
			free(cur_line);
			break ;
		}
		if (cur_line[ft_strlen(cur_line) - 1] == '\n')
			cur_line[ft_strlen(cur_line) - 1] = '\0';
		if (is_delim(cur_line, delim, cmp_len))
		{
			free(cur_line);
			break ;
		}
		write_lines_in_here_doc(cur_line, fd);
		free(cur_line);
		write(1, "heredoc> ", 10);
		cur_line = get_next_line(0);
	}
	if (cur_line == NULL && g_signal != 130)
		handle_heredoc_eof(delim);
}

void	fill_here_doc(int fd, char *delim)
{
	int					cmp_len;
	struct sigaction	old_int;
	struct sigaction	old_quit;
	struct sigaction	new_act;

	cmp_len = ft_strlen(delim);
	new_act.sa_handler = handle_heredoc_sigint;
	sigemptyset(&new_act.sa_mask);
	new_act.sa_flags = 0;
	sigaction(SIGINT, &new_act, &old_int);
	new_act.sa_handler = SIG_IGN;
	sigaction(SIGQUIT, &new_act, &old_quit);
	heredoc_loop(fd, delim, cmp_len);
	sigaction(SIGINT, &old_int, NULL);
	sigaction(SIGQUIT, &old_quit, NULL);
}
