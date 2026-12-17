#include "codexion.h"


void data_to_tconfig(t_config *config, int *nums, char *mode)
{
    config->number_of_coders = nums[0];
    config->time_to_burnout = nums[1];
    config->time_to_compile = nums[2];
    config->time_to_debug = nums[3];
    config->time_to_refactor = nums[4];
    config->number_of_compiles_required = nums[5];
    config->dongle_cooldown = nums[6];
    config->scheduler = mode;
}

/*
Ejecuta la la funcion de parseo, crea y le da valor al array de numeros y al dato de schedule.
si no ha habido nungun error, coge esos datos y se los pasa a la estructura de 
configuracion, para guardarlos ahi
*/
int parse_to_tconfig(int argc, char **argv, t_config *config)
{
    char *mode;
    int nums[7];
    int result_parsing = 0;

    printf("%s\n", parsing(nums, &mode, argv, argc, &result_parsing));
    if (!result_parsing)
        return (0);
    printf("%s", "The parameters are right, we can continue\n");
    data_to_tconfig(config, nums, mode);
    return (1);
}


void data_to_coders(t_coder *coders, int num_of_coders)
{
    int i = 0;
    while (i < num_of_coders)
    {
        coders[i].id = i;
        coders[i].compile_count = 0;
        i++; 
    }    
}


void data_to_dongles(t_dongle *dongles, int num_dongles)
{
    int i = 0;

    while (i < num_dongles)
    {
        dongles[i].id = i;
        dongles[i].free = 1;
        dongles[i].available_at = 0;
        i++;
    } 
}


int init_structures(t_config config, t_coder **coders, t_dongle **dongles)
{
    *coders = malloc(sizeof(t_coder) * config.number_of_coders);
    if (!*coders)
        return (0);
    data_to_coders(*coders, config.number_of_coders);
    *dongles = malloc(sizeof(t_dongle) * config.number_of_coders);
    if (!*dongles)
    {
        free(*coders);
        return (0);
    }

    data_to_dongles(*dongles, config.number_of_coders);
    printf("Todas las estructuras inicializadas y creadas\n");
    return (1);
}