#include "spolocne.h"
#include "vstup.h"
#include "skore.h"
#include "singleplayer.h"
#include "multiplayer.h"
#include "algoritmus.h"

#include <time.h>

int g_pocet_tahov = 0;
char g_vitaz_meno[50] = "";

int main()
{
    srand(time(NULL));
    int znova = 1;

    while (znova == 1) {
        int mod;
        int velkost_hry;
        int pocet_vyhernych;

        // vynulovanie pred novou hrou
        g_pocet_tahov = 0;
        strcpy(g_vitaz_meno, "");

        printf("\nVyber moznost hrania:\n");
        printf("1. Singleplayer\n");
        printf("2. Multiplayer\n");
        printf("3. Proti algoritmu\n");
        printf("Zadaj svoju volbu: ");
        mod = nacitaj_cislo(1, 3);

        printf("\nZadaj velkost hracej plochy (3 az %d): ", MAX_VELKOST);
        velkost_hry = nacitaj_cislo(3, MAX_VELKOST);

        if (velkost_hry == 3) {
            pocet_vyhernych = 3;
            printf("Pri ploche 3x3 su potrebne 3 v rade.\n");
        }
        else {
            printf("Zadaj pocet vyhernych v rade (3 az %d): ", velkost_hry);
            pocet_vyhernych = nacitaj_cislo(3, velkost_hry);
        }

        int celkovy_pocet = velkost_hry * velkost_hry;

        char* pole = (char*)malloc(celkovy_pocet);
        if (pole == NULL) {
            printf("Chyba pamate!\n");
            return 1;
        }

        for (int i = 0; i < celkovy_pocet; i++) {
            pole[i] = ' ';
        }

        if (mod == 1) {
            hraSP(velkost_hry, pocet_vyhernych, celkovy_pocet, pole);
        }
        else if (mod == 2) {
            hraMP(velkost_hry, pocet_vyhernych, celkovy_pocet, pole);
        }
        else {
            hraAlgoritmus(velkost_hry, pocet_vyhernych, celkovy_pocet, pole);
        }

        // ak niekto vyhral ulozime skore
        // vitaz robil posledny tah, takze jeho tahy su (vsetky + 1) / 2
        if (strlen(g_vitaz_meno) > 0) {
            int tahy_vitaza = (g_pocet_tahov + 1) / 2;
            uloz_skore(g_vitaz_meno, tahy_vitaza, mod, velkost_hry, pocet_vyhernych);
        }

        free(pole);

        printf("\nChces hrat znova?\n");
        printf("1 - Ano\n");
        printf("0 - Nie\n");
        printf("Tvoja volba: ");
        znova = nacitaj_cislo(0, 1);
    }

    printf("\nKoniec hry. Dovidenia!\n");
    return 0;
}
