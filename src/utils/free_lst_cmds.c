/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_lst_cmds.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <lle-cout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 15:52:24 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/11 15:59:16 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	free_cmds(t_token **save)
{
	int		i;

	i = 0;
	while (save && save[i])
	{
		if (save[i]->type == CMD)
			free_cmd_struct(save[i]->cmd);
		free(save[i]);
		i++;
	}
}

void	free_cmd_struct(t_cmd *cmd)
{
	ft_free((void **)&cmd->exec_path);
	ft_free2((void ***)&cmd->exec_args);
	free_redir(cmd->redir);
	free(cmd);
}

void	free_redir(t_redir *redir)
{
	t_redir	*cur;

	while (redir)
	{
		cur = redir->next;
		ft_free((void **)&redir->value);
		ft_free((void **)&redir);
		redir = cur;
	}
}

void	free_pipelines(t_pipeline **pipelines)
{
	int	i;

	i = 0;
	if (!pipelines)
		return ;
	while (pipelines[i])
	{
		free(pipelines[i]->cmds);
		free(pipelines[i]);
		i++;
	}
	free(pipelines);
}
