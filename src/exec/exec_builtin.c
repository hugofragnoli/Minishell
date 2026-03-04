/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 12:29:46 by hugofragnol       #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	print_err(char *value, char *err, int fd);

bool	is_builtin_exec(t_shell *sh, t_cmd *cmd)
{
	int	fd;

	if (is_builtin(cmd->exec_args[0]) == false)
		return (false);
	fd = get_builtin_redir_fd(cmd->redir);
	if (fd == -1)
	{
		sh->exit_code = 1;
		return (true);
	}
	exec_builtin(sh, cmd, fd);
	if (fd != 1)
		close(fd);
	return (true);
}

bool	exec_builtin(t_shell *sh, t_cmd *cmd, int fd)
{
	if (!ft_strcmp(cmd->exec_path, "echo"))
		builtin_echo(sh, cmd, fd);
	else if (!ft_strcmp(cmd->exec_path, "cd"))
		builtin_cd(sh, cmd);
	else if (!ft_strcmp(cmd->exec_path, "pwd"))
		builtin_pwd(sh, cmd, fd);
	else if (!ft_strcmp(cmd->exec_path, "exit"))
		builtin_exit(sh, cmd);
	else if (!ft_strcmp(cmd->exec_path, "env"))
		builtin_env(sh, cmd, fd);
	else if (!ft_strcmp(cmd->exec_path, "export"))
		builtin_export(sh, cmd, fd);
	else if (!ft_strcmp(cmd->exec_path, "unset"))
		builtin_unset(sh, cmd);
	else
		return (false);
	return (true);
}

bool	is_builtin(char *cmd)
{
	if (!ft_strcmp(cmd, "echo"))
		return (true);
	else if (!ft_strcmp(cmd, "cd"))
		return (true);
	else if (!ft_strcmp(cmd, "pwd"))
		return (true);
	else if (!ft_strcmp(cmd, "exit"))
		return (true);
	else if (!ft_strcmp(cmd, "env"))
		return (true);
	else if (!ft_strcmp(cmd, "export"))
		return (true);
	else if (!ft_strcmp(cmd, "unset"))
		return (true);
	else
		return (false);
}

int	get_builtin_redir_fd(t_redir *head)
{
	int	fd;
	int	tmp_fd;

	fd = 1;
	while (head)
	{
		if (head->redir == INFILE || head->redir == HERE_DOC)
		{
			tmp_fd = open_infile(head->value, head->redir);
			if (tmp_fd == -1)
				return (print_err(head->value, strerror(errno), fd));
			close(tmp_fd);
		}
		else if (head->redir == OUTFILE || head->redir == APPEND)
		{
			if (fd != 1)
				close(fd);
			fd = open_outfile(head->value, head->redir);
			if (fd == -1)
				return (print_err(head->value, strerror(errno), tmp_fd));
		}
		head = head->next;
	}
	return (fd);
}

static int	print_err(char *value, char *err, int fd)
{
	if (fd != 1 && fd != -1)
		close(fd);
	ft_printf(STDERR_FILENO, REDIR_ERR, value, err);
	return (-1);
}
