#include <stdio.h>
#include <ctype.h>

/* Delka retezce: posouvame ukazatel, dokud nenarazime na '\0'. */
int my_strlen(const char *s)
{
    const char *p = s;
    while (*p != '\0') {
        p++;
    }
    return (int) (p - s);
}

/* Otoci retezec na miste dvema ukazateli, ktere jdou proti sobe. */
void reverse(char *s)
{
    if (*s == '\0') {
        return;
    }
    char *left = s;
    char *right = s + my_strlen(s) - 1;
    while (left < right) {
        char tmp = *left;
        *left = *right;
        *right = tmp;
        left++;
        right--;
    }
}

/* Palindrom: porovnavame jen pismena, bez ohledu na velikost. */
int is_palindrome(const char *s)
{
    if (*s == '\0') {
        return 1;
    }
    const char *left = s;
    const char *right = s + my_strlen(s) - 1;
    while (left < right) {
        if (!isalpha((unsigned char) *left)) {
            left++;
        } else if (!isalpha((unsigned char) *right)) {
            right--;
        } else {
            if (tolower((unsigned char) *left) != tolower((unsigned char) *right)) {
                return 0;
            }
            left++;
            right--;
        }
    }
    return 1;
}

int main(void)
{
    char line[102];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *p = line;
        while (*p != '\0' && *p != '\n') {
            p++;
        }
        *p = '\0';

        int len = my_strlen(line);
        int pal = is_palindrome(line);
        reverse(line);
        printf("%d [%s] %s\n", len, line, pal ? "palindrome" : "-");
    }
    return 0;
}
