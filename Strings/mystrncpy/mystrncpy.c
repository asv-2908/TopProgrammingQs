#include <stddef.h>
#include <stdio.h>

char *my_strncpy(char *dest, const char *src, size_t n)
{
    char *original_dest = dest;

    while (n && (*src != '\0'))
    {
        *dest++ = *src++;
        n--;
    }

    while (n)
    {
        *dest++ = '\0';
        n--;
    }

    return original_dest;
}

int main(void)
{
    char buffer[20] = {0};
    char *result = my_strncpy(buffer, "Hello, world!", 5);

    printf("Copied string: %s\n", result);
    return 0;
}

