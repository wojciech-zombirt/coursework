#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


char *read_line(FILE *in)
{
    size_t cap =16, len=0;
    char *buf = malloc(cap);
    if (!buf) {fprintf(stderr, "out of memory\n"); exit(1);}

    int c;
    while ((c = getc(in)) != EOF && c!='\n')
    {
        if (len + 1 >= cap)
        {
            cap *= 2;
            char * tmp = realloc(buf, cap);
            if (!tmp) {fprintf(stderr, "out of memory"); free(buf); exit(1);}
            buf = tmp;
        }
        buf[len++] = (char)c;
        }
    if (c == EOF && len == 0){
        free(buf);
        return NULL;
    }
    buf[len] = '\0';
    return buf;
}
int main(int argc, char *argv[])


{
    if (argc != 2)
    {
        fprintf(stderr, "usage: %s infile \n ", argv[0]);
        return 1;
    }
    FILE *in= fopen(argv[1], "r");
    if (!in) { perror("fopen"); return 1; }

    fclose(in);
    return 0;
}
