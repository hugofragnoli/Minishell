/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_fork_clean.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:29:07 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 14:36:40 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	stat_arg(t_shell *sh, t_cmd *cmd);

void	fork_exit(t_shell *sh, t_cmd *cmd)
{
	if (sh->exit_code == 126)
		ft_printf(STDERR_FILENO, PDENIED_ERR, cmd->exec_args[0]);
	else if (sh->exit_code == 127)
		ft_printf(STDERR_FILENO, NOTFOUND_ERR, cmd->exec_args[0]);
	clean_shell(sh);
	close(STDIN_FILENO);
	close(STDOUT_FILENO);
	close(STDERR_FILENO);
	exit(sh->exit_code);
}

void	handle_execve_fail(t_shell *sh, t_cmd *cmd)
{
	stat_arg(sh, cmd);
	clean_shell(sh);
	close(STDIN_FILENO);
	close(STDOUT_FILENO);
	close(STDERR_FILENO);
	exit(sh->exit_code);
}

static void	stat_arg(t_shell *sh, t_cmd *cmd)
{
	struct stat	info;

	if (stat(cmd->exec_path, &info) == 0)
	{
		if (S_ISDIR(info.st_mode))
		{
			ft_printf(STDERR_FILENO, DIR_ERR, cmd->exec_args[0]);
			sh->exit_code = 126;
		}
		else if (access(cmd->exec_path, X_OK) == -1)
		{
			ft_printf(STDERR_FILENO, PDENIED_ERR, cmd->exec_args[0]);
			sh->exit_code = 126;
		}
		else
		{
			ft_printf(STDERR_FILENO, EXECVE_ERR, cmd->exec_args[0]);
			sh->exit_code = 1;
		}
	}
	else
	{
		ft_printf(STDERR_FILENO, EXECVE_ERR, cmd->exec_args[0]);
		sh->exit_code = 1;
	}
}
