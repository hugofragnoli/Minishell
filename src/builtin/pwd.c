/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 21:44:37 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	builtin_pwd(t_shell *sh, t_cmd *cmd, int fd)
{
	char	cwd[4096];

	(void)sh;
	(void)cmd;
	if (getcwd(cwd, sizeof(cwd)))
	{
		ft_printf(fd, "%s\n", cwd);
		sh->exit_code = 0;
		return ;
	}
	perror("pwd");
	sh->exit_code = 1;
	return ;
}
