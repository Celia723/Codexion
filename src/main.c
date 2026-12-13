#include "codexion.h"

int main(int argc, char **argv)
{
    t_config config;
    t_coder *coders;
    t_dongle *dongles;

    if (!parse_to_tconfig(argc, argv, &config))
        return (1);
    if(!init_structures(config, &coders, &dongles))
        return (1);
    free(coders);
    free(dongles);
    return (0);
}
