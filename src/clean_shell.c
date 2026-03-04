/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_shell.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 12:13:04 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 17:39:09 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	clean_shell(t_shell *sh)
{
	if (g_signal == 130)
		sh->exit_code = 130;
	ft_free((void **)&sh->rl_string);
	ft_free((void **)&sh->loc);
	ft_free2((void ***)&sh->env);
	ft_free2((void ***)&sh->path);
	clean_pipes(sh);
	free_ast(sh->root, -1);
	sh->root = NULL;
	free_cmds(sh->save);
	free(sh->save);
	sh->save = NULL;
	sh->tokens = NULL;
	sh->save = NULL;
	rl_clear_history();
}

void	another_one(t_shell *sh)
{
	setup_shell_signals();
	if (g_signal == 130)
		sh->exit_code = 130;
	g_signal = 0;
	ft_free((void **)&sh->rl_string);
	ft_free2((void ***)&sh->path);
	clean_pipes(sh);
	free_ast(sh->root, -1);
	sh->root = NULL;
	free_cmds(sh->save);
	free(sh->save);
	sh->save = NULL;
	sh->tokens = NULL;
	sh->save = NULL;
}

void	clean_pipes(t_shell *sh)
{
	size_t	i;

	i = 0;
	while (sh->pipes && sh->pipes[i])
	{
		close(sh->pipes[i][0]);
		close(sh->pipes[i][1]);
		i++;
	}
	ft_free2((void ***)&sh->pipes);
}
