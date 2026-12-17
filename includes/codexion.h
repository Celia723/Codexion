#ifndef CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include <pthread.h>
# include <stdio.h>


typedef struct s_config
{
    int number_of_coders;
    int time_to_burnout;
    int time_to_compile;
    int time_to_debug;
    int time_to_refactor;
    int number_of_compiles_required;
    int dongle_cooldown;
    char *scheduler;
}   t_config;


typedef struct s_coder
{
    int id;
    int compile_count;
}   t_coder;


typedef struct s_dongle
{
    int id;
    int free;
    long long available_at;
}   t_dongle;


int is_number(char *param);
int safe_atoi(char *param, int *error);
int parse_numbers(int nums[], char **argv);
int parse_text(char **argv, char **mode);
char *parsing(int nums[], char **mode, char **argv, int argc, int *result);
void data_to_tconfig(t_config *config, int *nums, char *mode);
int parse_to_tconfig(int argc, char **argv, t_config *config);
void data_to_coders(t_coder *coders, int num_of_coders);
void data_to_dongles(t_dongle *dongles, int num_dongles);
int init_structures(t_config config, t_coder **coders, t_dongle **dongles);

#endif