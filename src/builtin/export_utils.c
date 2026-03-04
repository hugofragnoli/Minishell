/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 02:23:01 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 16:29:31 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	env_export_helper(t_shell *sh, int env_len, char *entry);

/* Assemble key=val and export to env */
void	env_export2(t_shell *sh, char *key, char *val)
{
	char	*full_var;

	full_var = ft_strjoin_3(key, "=", val);
	if (!full_var)
	{
		perror("export");
		return ;
	}
	env_export(sh, full_var);
}

/* Add/modify full entry to env
entry should be malloc
entry should contain '=' or undefined behaviour */
void	env_export(t_shell *sh, char *entry)
{
	int		i;
	int		len;

	i = 0;
	len = ft_firstchar(entry, '=');
	if (!entry || len == -1)
		return ;
	while (sh->env && sh->env[i])
	{
		if (!ft_strncmp(sh->env[i], entry, len) && sh->env[i][len] == '=')
		{
			free(sh->env[i]);
			sh->env[i] = entry;
			return ;
		}
		i++;
	}
	env_export_helper(sh, i, entry);
}

/* Add a new entry to env if env_export() didn't find preexisting value */
static void	env_export_helper(t_shell *sh, int env_len, char *entry)
{
	char	**new_env;

	new_env = ft_calloc(env_len + 2, sizeof(char *));
	if (!new_env)
	{
		perror("export");
		free(entry);
		return ;
	}
	env_len = 0;
	while (sh->env[env_len])
	{
		new_env[env_len] = sh->env[env_len];
		env_len++;
	}
	new_env[env_len] = entry;
	ft_free((void **)&sh->env);
	sh->env = new_env;
}
