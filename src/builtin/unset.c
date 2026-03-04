/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:48:45 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 16:29:52 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	ft_norme(t_shell *sh, char **new_env, char *unset);

void	builtin_unset(t_shell *sh, t_cmd *cmd)
{
	int	i;

	i = 1;
	sh->exit_code = 0;
	while (cmd->exec_args && cmd->exec_args[i])
	{
		env_unset(sh, cmd->exec_args[i]);
		i++;
	}
}

/* Remove key from env */
void	env_unset(t_shell *sh, char *key)
{
	char	*unset;
	char	**new_env;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	unset = env_get_entry(sh, key);
	if (!unset)
		return ;
	new_env = ft_calloc(ft_arraylen((void **)sh->env), sizeof (char *));
	if (!new_env)
		return ;
	while (sh->env && sh->env[j])
	{
		if (sh->env[j] == unset)
		{
			j++;
			continue ;
		}
		new_env[i] = sh->env[j];
		i++;
		j++;
	}
	ft_norme(sh, new_env, unset);
}

static void	ft_norme(t_shell *sh, char **new_env, char *unset)
{
	ft_free((void **)&sh->env);
	ft_free((void **)&unset);
	sh->env = new_env;
}
