
#include <stdio.h>
#include <string.h>

char first[100];
char second[100];
char name[200];
char str[100];
int year = 0;

int main() {

    printf("Geef je voornaam: ");
    scanf("%99s", first);

    printf("Geef je achternaam: ");
    scanf("%99s", second);

    int lengte = 0;
    while (second[lengte] != '\0') {
        char c = second[lengte];
        if (c >= 'a' && c <= 'z') {
            c = c - 32;
        }
        str[lengte] = c;
        lengte++;
    }
    str[lengte] = '\0';
printf("%s\n",str); 

    int result = strcmp(second, str);
    printf("Vergelijkingsresultaat (strcmp): %d\n", result);

    snprintf(name, sizeof(name), "%s %s", first, second);
    printf("Volledige naam: %s\n", name);


    printf("Geef je geboortejaar: ");
    scanf("%d", &year);
 
    snprintf(name, sizeof(name), "%s %s %d", first, second, year);
    printf("Samengevoegd met jaar: %s\n", name);

    char new_first[100];
    char new_second[100];
    int new_year;

    if (sscanf(name, "%99s %99s %d", new_first, new_second, &new_year) == 3) {
        printf("Uitgelezen met sscanf:\n");
        printf("Voornaam: %s\n", new_first);
        printf("Achternaam: %s\n", new_second);
        printf("Jaar: %d\n", new_year);
    } else {
        printf("Fout bij het uitlezen met sscanf.\n");
    }

    return 0;
}

