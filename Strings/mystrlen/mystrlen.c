#include <stddef.h>
#include <stdio.h>

size_t my_strlen(const char *str){
    if (str == NULL)
        return 0;

    size_t length = 0;
    const char *tmp = str;
    while (*tmp != '\0')
    {
        tmp++;
        length++;
    }

    return length;
}

int main(void)
{
    const char *mystr = "This is awesome";

    printf("Length of %s = %zu\n", mystr, my_strlen(mystr));
    return 0;
}