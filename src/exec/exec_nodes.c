/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_nodes.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 14:41:54 by hfragnol          #+#    #+#             */
/*   Updated: 2025/07/18 17:23:35 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	exec_subshell_child(t_shell *sh, t_ast *subshell)
{
	struct sigaction	sa;

	setup_child_signals();
	sa.sa_handler = handle_child_sigint;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	execute_ast(sh, subshell);
	clean_shell(sh);
	exit(sh->exit_code);
}

void	exec_subshell(t_shell *sh, t_ast *subshell)
{
	pid_t	pid;
	int		status;

	if (!subshell)
		return ;
	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		return ;
	}
	if (pid == 0)
		exec_subshell_child(sh, subshell);
	else
	{
		waitpid(pid, &status, 0);
		if (WIFEXITED(status))
			sh->exit_code = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			sh->exit_code = 128 + WTERMSIG(status);
	}
}

void	exec_and(t_shell *sh, t_ast *node)
{
	if (!node)
		return ;
	if (node->left)
		execute_ast_node(sh, node->left);
	if (sh->exit_code == 0 && node->right)
		execute_ast_node(sh, node->right);
}

void	exec_or(t_shell *sh, t_ast *node)
{
	if (!node)
		return ;
	if (node->left)
		execute_ast_node(sh, node->left);
	if (sh->exit_code != 0 && node->right)
		execute_ast_node(sh, node->right);
}

void	exec_pipeline(t_shell *sh, t_ast *pipe_node)
{
	int		nb_cmds;
	t_cmd	**cmds;

	(void)sh;
	nb_cmds = count_pipeline_cmds_rec(pipe_node);
	cmds = malloc(sizeof(t_cmd *) * (nb_cmds + 1));
	if (!cmds)
		return ;
	collect_pipeline_cmds(pipe_node, cmds, 0);
	cmds[nb_cmds] = NULL;
	pipex(sh, cmds, nb_cmds);
	free(cmds);
}
