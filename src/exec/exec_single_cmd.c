/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_single_cmd.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 15:08:08 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 17:39:09 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	exec_cmd(t_shell *sh, t_cmd *cmd)
{
	pid_t	pid;

	if (is_builtin_exec(sh, cmd) == true)
		return ;
	pid = fork();
	if (pid == -1)
		perror("fork");
	if (pid == 0)
	{
		if (handle_file_redir(cmd, -1, -1) == false)
		{
			sh->exit_code = 1;
			fork_exit(sh, cmd);
		}
		setup_child_signals();
		if (find_cmd_path(sh, cmd) == false)
			fork_exit(sh, cmd);
		execve(cmd->exec_path, cmd->exec_args, sh->env);
		handle_execve_fail(sh, cmd);
	}
	else
		wait_cmd(sh, pid);
}

void	wait_cmd(t_shell *sh, pid_t pid)
{
	int	exit;

	exit = 0;
	(void)sh;
	if (waitpid(pid, &exit, 0) == pid)
	{
		if (WIFEXITED(exit) == true)
			sh->exit_code = WEXITSTATUS(exit);
		else if (WIFSIGNALED(exit) == true)
			sh->exit_code = WTERMSIG(exit) + 128;
	}
	if (sh->exit_code == 131)
		ft_printf(STDERR_FILENO, "Quit (core dumped)\n");
	if (sh->exit_code == 130)
		ft_printf(STDERR_FILENO, "\n");
}
