#include "codexion.h"


static int join_created_threads(pthread_t *threads, int count)
{
    int i;

    i = 0;
    while (i < count)
    {
        if (pthread_join(threads[i], NULL) != 0)
            return (0);
        i++;
    }
    return (1);
}

int create_threads(int num_of_coders, t_coder *coders,
    pthread_t **threads, void *(*coder_routine)(void *))
{
    int i;

    i = 0;
    *threads = malloc(sizeof(pthread_t) * num_of_coders);
    if (!(*threads))
        return (0);
    while (i < num_of_coders)
    {
        if (pthread_create(&(*threads)[i], NULL,
                coder_routine, &coders[i]) != 0)
        {
            join_created_threads(*threads, i);
            free(*threads);
            *threads = NULL;
            return (0);
        }
        i++;
    }
    if (!join_created_threads(*threads, num_of_coders))
        return (0);
    return (1);
}

