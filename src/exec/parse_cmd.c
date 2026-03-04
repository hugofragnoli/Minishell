/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_cmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:29:10 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/14 17:03:55 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	exit_status(t_shell *sh);

static bool	exit_status(t_shell *sh);

bool	find_cmd_path(t_shell *sh, t_cmd *cmd)
{
	if (ft_strchr(cmd->exec_path, '/') != NULL)
	{
		sh->exit_code = test_access_exec(cmd->exec_path);
		return (sh->exit_code == 0);
	}
	sh->path = get_path(sh->env);
	if (!sh->path)
	{
		sh->exit_code = 127;
		return (false);
	}
	if (!assemble_cmd(sh, cmd, sh->path))
		return (false);
	return (true);
}

bool	assemble_cmd(t_shell *sh, t_cmd *cmd, char **path)
{
	int	i;
	int	tmp;

	i = 0;
	while (path && path[i])
	{
		ft_free((void **)&cmd->exec_path);
		cmd->exec_path = ft_strjoin_3(path[i], "/", cmd->exec_args[0]);
		if (!cmd->exec_path)
			return (false);
		tmp = test_access_exec(cmd->exec_path);
		if (tmp == 0)
		{
			sh->exit_code = 0;
			return (true);
		}
		else if (tmp == 126)
			sh->exit_code = 126;
		i++;
	}
	return (exit_status(sh));
}

static bool	exit_status(t_shell *sh)
{
	(void)sh;
	if (sh->exit_code == 126)
		return (false);
	else
	{
		sh->exit_code = 127;
		return (false);
	}
}
