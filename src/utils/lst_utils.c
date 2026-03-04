/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <lle-cout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 13:13:17 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/13 19:18:47 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_token	*ft_lstnew(t_type type, char *token)
{
	t_token	*new;

	new = malloc(sizeof (t_token));
	if (!new)
		return (NULL);
	ft_bzero((void *)new, sizeof (t_token));
	new->type = type;
	new->token = token;
	return (new);
}

void	ft_lstadd_back(t_token **head, t_token *node)
{
	t_token	*ptr;

	if (!node)
		return ;
	if (!(*head))
	{
		*head = node;
		(*head)->previous = NULL;
		(*head)->next = NULL;
		return ;
	}
	ptr = ft_lstlast(*head);
	node->previous = ptr;
	node->next = NULL;
	ptr->next = node;
}

int	ft_lstsize(t_token *head)
{
	int	count;

	count = 0;
	while (head != NULL)
	{
		head = head->next;
		count++;
	}
	return (count);
}

t_token	*ft_lstlast(t_token *node)
{
	if (!node)
		return (NULL);
	while (node->next != NULL)
		node = node->next;
	return (node);
}

void	ft_lstclear(t_token **head)
{
	t_token	*tmp;

	if (!head)
		return ;
	while (*head)
	{
		tmp = (*head)->next;
		ft_free((void **)&(*head)->token);
		free(*head);
		*head = tmp;
	}
}
