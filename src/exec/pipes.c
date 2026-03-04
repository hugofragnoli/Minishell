/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <lle-cout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:29:13 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/07 16:59:30 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// Compter les nodes pipes puis while (i < node pipes)
bool	create_pipes(t_shell *sh, int count)
{
	int	i;

	i = 0;
	sh->pipes = malloc((count + 1) * sizeof(int *));
	if (!sh->pipes)
		return (false);
	while (i < count)
	{
		sh->pipes[i] = malloc(sizeof(int) * 2);
		if (!sh->pipes[i])
		{
			pipe_error(sh, i, false);
			return (false);
		}
		if (pipe(sh->pipes[i]) == -1)
		{
			pipe_error(sh, i, true);
			return (false);
		}
		i++;
	}
	sh->pipes[i] = NULL;
	return (true);
}

void	pipe_error(t_shell *sh, int fail_index, bool close_at_index)
{
	int	i;

	i = 0;
	perror("pipe");
	while (i < fail_index)
	{
		close(sh->pipes[i][0]);
		close(sh->pipes[i][1]);
		free(sh->pipes[i]);
		i++;
	}
	if (close_at_index == true)
	{
		close(sh->pipes[i][0]);
		close(sh->pipes[i][1]);
	}
	free(sh->pipes[i]);
	free(sh->pipes);
	sh->pipes = NULL;
}
