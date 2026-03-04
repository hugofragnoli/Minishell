/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipeline.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:28:08 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 17:39:08 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	pipex(t_shell *sh, t_cmd **cmds, int count)
{
	int		i;
	pid_t	pid;

	i = 0;
	if (create_pipes(sh, count - 1) == false)
		return ;
	while (cmds[i])
	{
		pid = fork();
		if (pid == -1)
			perror("fork");
		else if (pid == 0)
		{
			setup_child_signals();
			exec_pipe_cmd(sh, cmds, i);
		}
		i++;
	}
	clean_pipes(sh);
	wait_pipe_cmd(sh, pid, i);
}

void	exec_pipe_cmd(t_shell *sh, t_cmd **cmds, int index)
{
	t_cmd	*cmd;

	cmd = cmds[index];
	free(cmds);
	set_pipes(sh, cmd ->redir, index);
	clean_pipes(sh);
	if (handle_file_redir(cmd, -1, -1) == false)
	{
		sh->exit_code = 1;
		fork_exit(sh, cmd);
	}
	if (is_builtin(cmd->exec_path) == true)
		handle_fork_builtin(sh, cmd);
	if (find_cmd_path(sh, cmd) == false)
		fork_exit(sh, cmd);
	execve(cmd->exec_path, cmd->exec_args, sh->env);
	handle_execve_fail(sh, cmd);
}

void	handle_fork_builtin(t_shell *sh, t_cmd *cmd)
{
	exec_builtin(sh, cmd, STDOUT_FILENO);
	fork_exit(sh, cmd);
}

void	set_pipes(t_shell *sh, t_redir *redir, int index)
{
	bool	in;
	bool	out;

	in = false;
	out = false;
	while (redir)
	{
		if (redir->redir == OUTFILE || redir->redir == APPEND)
			out = true;
		if (redir->redir == INFILE || redir->redir == HERE_DOC)
			in = true;
		redir = redir->next;
	}
	if (in == false && index > 0)
		ft_dup2(sh->pipes[index - 1][READ], STDIN_FILENO);
	if ((out == false && sh->pipes[index] != NULL))
		ft_dup2(sh->pipes[index][WRITE], STDOUT_FILENO);
}

void	wait_pipe_cmd(t_shell *sh, pid_t pid, int count)
{
	int	exit;

	exit = 0;
	(void)sh;
	while (count > 0)
	{
		if (waitpid(-1, &exit, 0) == pid)
		{
			if (WIFEXITED(exit) == true)
				sh->exit_code = WEXITSTATUS(exit);
			else if (WIFSIGNALED(exit) == true)
				sh->exit_code = WTERMSIG(exit) + 128;
		}
		count--;
	}
	if (sh->exit_code == 131)
		ft_printf(STDERR_FILENO, "Quit (core dumped)\n");
	if (sh->exit_code == 130)
		ft_printf(STDERR_FILENO, "\n");
}
