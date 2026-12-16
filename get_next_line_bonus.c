/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-khya <sel-khya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:26:41 by sel-khya          #+#    #+#             */
/*   Updated: 2026/12/15 21:04:33 by sel-khya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static t_list	*buffer[SOFT_LIMIT_FD];
	char			*line;

	if (fd < 0 || fd >= SOFT_LIMIT_FD || BUFFER_SIZE <= 0
		|| read(fd, NULL, 0) < 0)
	{
		if (fd > 0 && fd < SOFT_LIMIT_FD)
			free_list(&buffer[fd]);
		return (NULL);
	}
	read_and_stash(fd, &buffer[fd]);
	if (!buffer[fd])
		return (NULL);
	line = extract_line(buffer[fd]);
	clean_stash(&buffer[fd]);
	return (line);
}

void	read_and_stash(int fd, t_list **stash)
{
	char	*buf;
	int		nb_read;

	nb_read = -1;
	while (!found_newline(*stash) && nb_read != 0)
	{
		buf = malloc(BUFFER_SIZE + 1);
		if (!buf)
			return ;
		nb_read = read(fd, buf, BUFFER_SIZE);
		if ((*stash == NULL && nb_read == 0) || nb_read == -1)
		{
			free(buf);
			return ;
		}
		buf[nb_read] = '\0';
		add_to_stash(stash, buf, nb_read);
		free(buf);
	}
}

void	add_to_stash(t_list **stash, char *buf, int nb_read)
{
	int			i;
	t_list		*last;
	t_list		*new_node;

	new_node = malloc(sizeof(t_list));
	if (!new_node)
		return ;
	new_node->next = NULL;
	new_node->content = malloc(nb_read + 1);
	if (!new_node->content)
		return (free(new_node));
	i = -1;
	while (++i < nb_read)
		new_node->content[i] = buf[i];
	new_node->content[i] = '\0';
	if (*stash == NULL)
	{
		*stash = new_node;
		return ;
	}
	last = *stash;
	while (last->next)
		last = last->next;
	last->next = new_node;
}

char	*extract_line(t_list *stash)
{
	int					i;
	int					k;
	char				*buf;

	if (!stash)
		return (NULL);
	buf = malloc(line_len(stash) + 1);
	if (!buf)
		return (NULL);
	k = 0;
	while (stash)
	{
		i = 0;
		while (stash->content[i] != '\n' && stash->content[i])
			buf[k++] = stash->content[i++];
		if (stash->content[i] == '\n')
		{
			buf[k++] = '\n';
			break ;
		}
		stash = stash->next;
	}
	buf[k] = '\0';
	return (buf);
}

void	clean_stash(t_list **stash)
{
	t_list		*last;
	t_list		*clean_node;
	int			i;
	int			len;

	i = 0;
	len = 0;
	if (!stash || !*stash)
		return ;
	last = *stash;
	while (last->next)
		last = last->next;
	while (last->content[i] != '\n' && last->content[i])
		i++;
	if (last->content[i] == '\n')
		i++;
	while (last->content[i + len])
		len++;
	if (len == 0)
	{
		return (free_list(stash));
	}
	clean_node = create_clean_node(last, i, len);
	free_list(stash);
	*stash = clean_node;
}
