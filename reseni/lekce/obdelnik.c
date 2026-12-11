#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Prevede cely retezec na kladne cele cislo, pri chybe vrati -1. */
int parse_positive(const char *s)
{
    char *end;
    long n = strtol(s, &end, 10);
    if (end == s || *end != '\0' || n <= 0 || n > 1000) {
        return -1;
    }
    return (int) n;
}

int main(int argc, char **argv)
{
    if (argc != 4) {
        printf("Wrong parameters\n");
        return 1;
    }
    int width = parse_positive(argv[1]);
    int height = parse_positive(argv[2]);
    if (width < 0 || height < 0 || strlen(argv[3]) != 1) {
        printf("Wrong parameters\n");
        return 1;
    }
    char c = argv[3][0];

    for (int r = 0; r < height; r++) {
        for (int s = 0; s < width; s++) {
            int edge = r == 0 || r == height - 1 || s == 0 || s == width - 1;
            putchar(edge ? c : ' ');
        }
        putchar('\n');
    }
    return 0;
}
