/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imelkonj <imelkonj@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 21:02:21 by imelkonj          #+#    #+#             */
/*   Updated: 2026/11/10 13:57:15 by imelkonj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen_gnl(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

char	*ft_strchr_gnl(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if (c == '\0')
		return ((char *)s);
	return (NULL);
}

char	*ft_strjoin_gnl(char const *s1, char *s2)
{
	char	*new_str;
	size_t	i;
	size_t	len1;

	i = 0;
	len1 = 0;
	if (!s2)
		return (NULL);
	if (s1)
		len1 = ft_strlen_gnl(s1);
	new_str = malloc(len1 + ft_strlen_gnl(s2) + 1);
	if (!new_str)
		return (NULL);
	while (i < len1 + ft_strlen_gnl(s2))
	{
		if (i < len1)
			new_str[i] = s1[i];
		else
			new_str[i] = s2[i - len1];
		i++;
	}
	new_str[i] = '\0';
	return (new_str);
}

char	*ft_substr_gnl(char const *s, unsigned int start, size_t len)
{
	char	*copy;
	size_t	i;
	size_t	max_l;

	i = 0;
	if (start >= ft_strlen_gnl(s))
		return (NULL);
	max_l = ft_strlen_gnl(s) - start;
	if (max_l > len)
		max_l = len;
	copy = malloc(max_l +1);
	if (!copy)
		return (NULL);
	while (i < max_l)
	{
		copy[i] = s[start + i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}
