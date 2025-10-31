#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *str;
    int len;
} CString;

// ----------------- functies -----------------

CString *Init_CString(char *str) //ontvangen van pointer met characters (dus een string)
{
    CString *p = malloc(sizeof(CString)); //plaats voor de struct maar
    p->len = strlen(str); //geeft lengte aan de p pointer naar struct en in struct word len gelijk aan ...
    p->str = malloc(p->len + 1); //reserveerd plaats voor de string waar de pointer van string naar toe gaat wijzen
    strcpy(p->str, str);     //zet string in die plaats van de pointer              
    return p;
}

void Delete_CString(CString *p)
{
    free(p->str);     //eerste plaats waar pointer naar wijst weg doen en dan de pointer
    free(p);        
}

char Chomp(CString *cstring)
{
    char lastchar = cstring->str[cstring->len - 1];  // begint bij nul dus tot lengte -1 gaan
    cstring->str[cstring->len - 1] = '\0';          // op het einde een terinator zetten
    cstring->len--;                                 
    return lastchar;
}

CString *Append_Chars_To_CString(CString *p, char *str)
{
    p->len = p->len + strlen(str);          //de lengte aanpassen
    p->str = realloc(p->str, p->len + 1);     //extra plaats maken      
    strcat(p->str, str);    //voegt de 2 strings samen                        
    return p;
}

// ----------------- main -----------------

int main(void)
{
    CString *mystr;
    char c;

    mystr = Init_CString("Hello!");
    printf("Init:\n str: `%s' len: %d\n", mystr->str, mystr->len);

    c = Chomp(mystr);
    printf("Chomp '%c':\n str: `%s' len: %d\n", c, mystr->str, mystr->len);

    mystr = Append_Chars_To_CString(mystr, " world!");
    printf("Append:\n str: `%s' len: %d\n", mystr->str, mystr->len);

    Delete_CString(mystr);
    return 0;
}

