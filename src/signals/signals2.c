/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 14:59:23 by hugofragnol       #+#    #+#             */
/*   Updated: 2025/07/18 17:39:11 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	handle_heredoc_eof(char *delim)
{
	printf("\nminishell: warning: here-document"
		" delimited by end-of-file (wanted `");
	printf("%s`)\n", delim);
}

void	handle_ctrl_d(t_shell *sh)
{
	clean_shell(sh);
	printf("exit\n");
	exit(sh->exit_code);
}

void	handle_child_sigint(int sig)
{
	struct sigaction	sa;

	(void)sig;
	sa.sa_handler = handle_child_sigint;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	exit(130);
}
