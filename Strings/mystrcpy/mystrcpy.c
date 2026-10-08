#include <stdio.h>

char *my_strcpy(char *dest, const char *src);


char *my_strcpy(char *dest, const char *src)
{
    char *original_dest = dest;
    while((*original_dest++ = *src++) != '\0'){}

    return dest;
}

int main(void)
{
    const char *teststr = "Hello Anjali!";
    char destnew[100]; 

    my_strcpy(destnew, teststr);

    printf("Copied str = %s\n", destnew);
}