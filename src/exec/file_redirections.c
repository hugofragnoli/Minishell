/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_redirections.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:29:16 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	replace_std_fd(int fd_in, int fd_out);
static bool	failed_redir(int fd);

bool	handle_file_redir(t_cmd *cmd, int fd_in, int fd_out)
{
	t_redir	*cur;

	cur = cmd->redir;
	while (cur)
	{
		if (cur->redir == INFILE || cur->redir == HERE_DOC)
		{
			fd_in = handle_file(fd_in, cur->value, cur->redir, open_infile);
			if (fd_in == -1)
				return (failed_redir(fd_out));
		}
		else if (cur->redir == OUTFILE || cur->redir == APPEND)
		{
			fd_out = handle_file(fd_out, cur->value, cur->redir, open_outfile);
			if (fd_out == -1)
				return (failed_redir(fd_in));
		}
		cur = cur->next;
	}
	replace_std_fd(fd_in, fd_out);
	return (true);
}

static bool	failed_redir(int fd)
{
	if (fd != -1)
		close(fd);
	return (false);
}

int	handle_file(int fd, char *value, t_type type, int (*f)(char *, t_type))
{
	if (fd != -1)
		close(fd);
	fd = f(value, type);
	if (fd == -1)
		ft_printf(STDERR_FILENO, REDIR_ERR, value, strerror(errno));
	return (fd);
}

static void	replace_std_fd(int fd_in, int fd_out)
{
	if (fd_in != -1)
	{
		ft_dup2(fd_in, STDIN_FILENO);
		close(fd_in);
	}
	if (fd_out != -1)
	{
		ft_dup2(fd_out, STDOUT_FILENO);
		close(fd_out);
	}
}
