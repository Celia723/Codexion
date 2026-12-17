#include "codexion.h"

int main(int argc, char **argv)
{
    t_config config;
    t_coder *coders;
    t_dongle *dongles;
    pthread_t *coder_threads;

    if (!parse_to_tconfig(argc, argv, &config))
        return (1);
    if(!init_structures(config, &coders, &dongles))
        return (1);
    if (!create_threads(config.number_of_coders, coders,
            &coder_threads, coder_routine))
        return (1);
    free(coder_threads);
    free(coders);
    free(dongles);
    return (0);}
