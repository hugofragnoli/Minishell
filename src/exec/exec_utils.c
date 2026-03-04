/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:29:03 by lle-cout          #+#    #+#             */
/*   Updated: 2025/06/30 00:15:11 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	**get_path(char **env)
{
	int		i;
	char	**path;

	i = 0;
	while (env && env[i])
	{
		if (!ft_strncmp("PATH=", env[i], 5))
		{
			path = ft_split(&env[i][5], ':');
			if (!path)
			{
				perror("get_path: split");
				return (NULL);
			}
			else
				return (path);
		}
		i++;
	}
	return (NULL);
}

void	ft_dup2(int fd1, int fd2)
{
	if (dup2(fd1, fd2) == -1)
		perror("dup2");
}

int	test_access_exec(const char *cmd_path)
{
	if (!access(cmd_path, F_OK) && !access(cmd_path, X_OK))
		return (0);
	else if (!access(cmd_path, F_OK) && access(cmd_path, X_OK))
		return (126);
	else if (access(cmd_path, F_OK))
		return (127);
	return (1);
}
