"""
checks if the parameter is a truly number integuer. we checked it before the conversion
cause atoi do this: '123hola' = 123
"""
int is_number(char* param)
{
    int i = 0;
    while (param[i] != '\0')
    {
        if (param[i] < '0' || param[i] > '9')
            return 0;
        i++;
    }
    if (i == 0)
        return 0;
    return 1;
}

int parse_numbers(int nums[], char **argv)
{
    int i = 1;
    int j = 0;
    int param;

    while (i < 8)
    {
        param = argv[i];
        if (is_number(param))
            {
                nums[j] = atoi(param);
                i++;
                j++;
            }
        else
            return 0;
    }
    return 1;

}


"""
this function gets the int values and the way of choosing
the treads FIFO, edf
"""

int parsing(int nums[], char* choose)
{
    if (argc != 9)
        return ("The parameters are not right");
}

