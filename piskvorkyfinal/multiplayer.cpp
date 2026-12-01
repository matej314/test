#include "multiplayer.h"
#include "plocha.h"
#include "vstup.h"

// dvaja hraci sa striedaju
void hraMP(int velkost_hry, int pocet_vyhernych, int celkovy_pocet, char* pole) {
    char meno1[50];
    char meno2[50];
    char symbol1, symbol2;

    printf("Zadaj prezyvku prveho hraca: ");
    nacitaj_meno(meno1);

    printf("Zadaj prezyvku druheho hraca: ");
    nacitaj_meno(meno2);

    printf("\n%s, vyber si symbol:\n", meno1);
    printf("1. X\n");
    printf("2. O\n");
    printf("Tvoja volba: ");
    int volba = nacitaj_cislo(1, 2);

    if (volba == 1) {
        symbol1 = 'X';
        symbol2 = 'O';
    }
    else {
        symbol1 = 'O';
        symbol2 = 'X';
    }

    printf("\n%s hra za %c.\n", meno1, symbol1);
    printf("%s hra za %c.\n", meno2, symbol2);

    // zacina ten kto ma X
    int na_tahu; // 1 = prvy hrac, 2 = druhy hrac
    if (symbol1 == 'X') {
        na_tahu = 1;
    }
    else {
        na_tahu = 2;
    }

    while (1) {
        printf("\n");
        plocha(velkost_hry, pole);

        char* meno;
        char symbol;
        if (na_tahu == 1) {
            meno = meno1;
            symbol = symbol1;
        }
        else {
            meno = meno2;
            symbol = symbol2;
        }

        int tah = nacitaj_tah(meno, symbol, celkovy_pocet, pole);
        if (tah == -1) {
            printf("\nHra bola ukoncena.\n");
            break;
        }

        pole[tah] = symbol;
        g_pocet_tahov++;

        if (skontroluj_vyhru(velkost_hry, pocet_vyhernych, pole, symbol)) {
            printf("\n");
            plocha(velkost_hry, pole);
            printf("\nVyhral hrac %s (%c)!\n", meno, symbol);
            strcpy(g_vitaz_meno, meno);
            break;
        }

        if (je_remiza(celkovy_pocet, pole)) {
            printf("\n");
            plocha(velkost_hry, pole);
            printf("\nRemiza! Vsetky policka su plne.\n");
            break;
        }

        // vymena hracov
        if (na_tahu == 1) {
            na_tahu = 2;
        }
        else {
            na_tahu = 1;
        }
    }
}
