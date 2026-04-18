#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*Vytvořte pole řetězců a naplňte jej ze souboru načtenými větami oddělenými ‘\n‘. Napište funkci,
která vrátí počet výskytů zadaného znaku hledany. Počet řetězců lze specifikovat parametrem
pocet. Pro jednoduchost předpokládejme statické pole ukazatelů na char (tzn. předem definovaný
maximální počet řetězců)
Prototyp funkce:
int vyskyty(char* texty[], int pocet, char hledany)
Postup:
1) Vyřešit načítání řetězce ze souboru fopen("vety.txt","r");
fgets (buffer, velikostBufferu,vstupniSoubor )
!feof(vstupniSoubor)
2) Vyřešit dynamickou alokaci řetězce (velikost strlen()*sizeof(char))
3) Vyřešit výskyty jako práce s dvourozměrným polem + odalokování paměti*/

#define BUFF_SIZE 1000

int vyskyty(char* texty[], int pocet, char hledany) {

    int cnt = 1;
    for (int i = 0; i < pocet; i++) {
        for (int j = 0;texty[i][j]; j++) {
            if (texty[i][j] == hledany) {
                cnt++;
            }
        }
    }
    return cnt;
}



int main(void) {
    int cnt = 0;
    FILE* soubor = NULL;
    char buffer[BUFF_SIZE]={0};
    char* pole[100]={0};
    int radky = 0;

    char hledany='a';
    int pocet_vyskyty = 0;

    fopen_s(&soubor, "input.txt", "r");
    if (soubor == NULL) {
        printf("Soubor se nepodařilo otevřít.\n");
        return -1;
    }
    do {
        fgets(buffer, BUFF_SIZE, soubor);
        pole[radky]=(char*)calloc(strlen(buffer)+1,sizeof(char));
        strcpy(pole[radky],buffer);
        radky++;
        strcpy(buffer,"");

    }while(!feof(soubor));

    fclose(soubor);
    pocet_vyskyty = vyskyty(pole, radky, hledany);
    printf("Počet výskytů znaku '%c': %d\n", hledany, pocet_vyskyty);
    for (int i = 0; i < radky; i++) {
        free(pole[i]);
        pole[i] = NULL;
    }


    return 0;
}