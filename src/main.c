#include "codexion.h"

int main(int argc, char **argv)
{
    t_config config;
    t_coder *coders;
    t_dongle *dongles;

    if (!parse_to_tconfig(argc, argv, &config))
        return (1);
    coders = malloc(sizeof(t_coder) * config.number_of_coders);
    if (!coders)
        return (1);
    data_to_coders(coders, config.number_of_coders);
    dongles = malloc(sizeof(t_dongle) * config.number_of_coders);
    if (!dongles)
    {
        free(coders);
        return (1);
    }

    data_to_dongles(dongles, config.number_of_coders);
    printf("Todas las estructuras inicializadas y creadas");
    free(coders);
    free(dongles);
    return (0);
}
