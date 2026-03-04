/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 19:02:20 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	builtin_env(t_shell *sh, t_cmd *cmd, int fd)
{
	int	i;

	i = 0;
	(void)sh;
	(void)cmd;
	sh->exit_code = 0;
	while (sh->env && sh->env[i])
	{
		ft_printf(fd, "%s\n", sh->env[i]);
		i++;
	}
}

/* Get ptr to full env entry or NULL */
char	*env_get_entry(t_shell *sh, char *key)
{
	int		i;
	size_t	len;

	i = 0;
	len = ft_strlen(key);
	while (sh->env && sh->env[i])
	{
		if (!ft_strncmp(key, sh->env[i], len) && sh->env[i][len] == '=')
			return (sh->env[i]);
		i++;
	}
	return (NULL);
}

/* get ptr to env key value (after =) // null if non existing key */
char	*env_get_value(t_shell *sh, char *key)
{
	int		i;
	size_t	len;

	i = 0;
	len = ft_strlen(key);
	while (sh->env && sh->env[i])
	{
		if (!ft_strncmp(key, sh->env[i], len) && sh->env[i][len] == '=')
			return (&sh->env[i][len + 1]);
		i++;
	}
	return (NULL);
}
