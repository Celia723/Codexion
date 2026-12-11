
#include "codexion.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

/*
checks if the parameter is a truly number integer.
We check it before the conversion because atoi does this:
'123hola' = 123
*/
int is_number(char *param)
{
    int i = 0;
    while (param[i] != '\0')
    {
        if (param[i] < '0' || param[i] > '9')
            return (0);
        i++;
    }
    if (i == 0)
        return (0);
    return (1);
}

/*
convert the parameter into an integer. If an error occurs
because of overflow, it returns 0 and changes error to 1.
*/
int safe_atoi(char *param, int *error)
{
    int num;
    int digit;
    int i;

    num = 0;
    i = 0;
    while (param[i] != '\0')
    {
        digit = param[i] - '0';
        if (num > (INT_MAX - digit) / 10)
        {
            *error = 1;
            return (0);
        }
        num = num * 10 + digit;
        i++;
    }
    *error = 0;
    return (num);
}

/*
coge los argumentos y los convierte a numeros rellenando el array.
Return 0: si sale algo mal.
*/
int parse_numbers(int nums[], char **argv)
{
    int i = 1;
    int j = 0;
    int error = 0;

    while (i < 8)
    {
        if (is_number(argv[i]))
        {
            nums[j] = safe_atoi(argv[i], &error);
            if (error)
                return (0);
        }
        else
            return (0);
        i++;
        j++;
    }
    return (1);
}

/*
coge el argumento 8 y ve si es fifo, FIFO, edf, EDF.
*/
int parse_text(char **argv, char **mode)
{
    char *word = argv[8];

    if (strcmp(word, "fifo") == 0 || strcmp(word, "FIFO") == 0
        || strcmp(word, "edf") == 0 || strcmp(word, "EDF") == 0)
    {
        *mode = word;
        return (1);
    }
    else
        return (0);
}

/*
this function gets the int values and the way of choosing
the threads FIFO, edf.
*/
char *parsing(int nums[], char **mode, char **argv, int argc, int *result)
{
    if (argc != 9)
        return ("Is not the exact number of params required");

    if (!parse_numbers(nums, argv))
        return ("The number parameters are not correct");
    if (nums[0] <= 1)
        return ("The number of coders must be more than one");
    if (!parse_text(argv, mode))
        return ("The mode (fifo, edf) is not well specified");

    *result = 1;
    return ("The parameters are saved");
}

int main(int argc, char **argv)
{
    char *mode;
    int nums[7];
    int result_parsing = 0;

    printf("%s\n", parsing(nums, &mode, argv, argc, &result_parsing));
    if (!result_parsing)
        return (1);
    printf("%s", "son buenos los parametros, continuamos");
    return (0);
}

