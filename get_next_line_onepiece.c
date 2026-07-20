/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_onepiece.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlandi <dlandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/20 09:34:31 by dlandi            #+#    #+#             */
/*   Updated: 2026/07/20 09:49:42 by dlandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include "get_next_line.h"

char *get_next_line(int fd)
{
    static char *reserve;
    char        *bucket;
    char        *temp_storage;
    char        *line;
    char        *leftovers;
    int         bytes_read;
    int         i;
    int         j;
    int         found_newline;
    int         total_len;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);

    bucket = malloc(sizeof(char) * (BUFFER_SIZE + 1));
    if (bucket == NULL)
        return (NULL);

    found_newline = 0;
    while (found_newline == 0)
    {
        bytes_read = read(fd, bucket, BUFFER_SIZE);
        if (bytes_read <= 0)
            break;
        bucket[bytes_read] = '\0';

        if (reserve == NULL)
        {
            reserve = malloc(sizeof(char) * (bytes_read + 1));
            i = 0;
            while (i < bytes_read)
            {
                reserve[i] = bucket[i];
                i = i + 1;
            }
            reserve[i] = '\0';
        }
        else
        {
            i = 0;
            while (reserve[i] != '\0')
                i = i + 1;
            temp_storage = malloc(sizeof(char) * (i + bytes_read + 1));
            j = 0;
            while (j < i)
            {
                temp_storage[j] = reserve[j];
                j = j + 1;
            }
            i = 0;
            while (i < bytes_read)
            {
                temp_storage[j + i] = bucket[i];
                i = i + 1;
            }
            temp_storage[j + i] = '\0';
            free(reserve);
            reserve = temp_storage;
        }

        i = 0;
        while (reserve[i] != '\0')
        {
            if (reserve[i] == '\n')
            {
                found_newline = 1;
                break;
            }
            i = i + 1;
        }
    }
    free(bucket);

    if (reserve == NULL)
        return (NULL);

    i = 0;
    while (reserve[i] != '\0' && reserve[i] != '\n')
        i = i + 1;

    line = malloc(sizeof(char) * (i + 2));
    j = 0;
    while (j < i)
    {
        line[j] = reserve[j];
        j = j + 1;
    }
    if (reserve[i] == '\n')
    {
        line[j] = '\n';
        j = j + 1;
    }
    line[j] = '\0';

    if (reserve[i] == '\0')
    {
        free(reserve);
        reserve = NULL;
    }
    else
    {
        total_len = 0;
        while (reserve[total_len] != '\0')
            total_len = total_len + 1;
        leftovers = malloc(sizeof(char) * (total_len - i));
        j = 0;
        while (reserve[i + 1 + j] != '\0')
        {
            leftovers[j] = reserve[i + 1 + j];
            j = j + 1;
        }
        leftovers[j] = '\0';
        free(reserve);
        reserve = leftovers;
    }

    return (line);
}
