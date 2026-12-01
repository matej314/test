#include "singleplayer.h"
#include "plocha.h"
#include "vstup.h"

// hrac proti pocitacu, pocitac vybera nahodne
void hraSP(int velkost_hry, int pocet_vyhernych, int celkovy_pocet, char* pole) {
    char meno[50];
    char hrac;
    char pocitac;
    char na_tahu = 'X'; // vzdy zacina X

    printf("Zadaj svoju prezyvku: ");
    nacitaj_meno(meno);

    printf("\nVyber si symbol:\n");
    printf("1 - X\n");
    printf("2 - O\n");
    printf("Tvoja volba: ");
    int symbol = nacitaj_cislo(1, 2);

    if (symbol == 1) {
        hrac = 'X';
        pocitac = 'O';
    }
    else {
        hrac = 'O';
        pocitac = 'X';
    }

    printf("\nVitaj v hre, %s!\n", meno);
    printf("Ty si %c, pocitac je %c\n\n", hrac, pocitac);

    while (1) {
        plocha(velkost_hry, pole);

        if (na_tahu == hrac) {
            // tah hraca
            int tah = nacitaj_tah(meno, hrac, celkovy_pocet, pole);
            if (tah == -1) {
                printf("\nHra bola ukoncena.\n");
                break;
            }

            pole[tah] = hrac;
            g_pocet_tahov++;

            if (skontroluj_vyhru(velkost_hry, pocet_vyhernych, pole, hrac)) {
                plocha(velkost_hry, pole);
                printf("\nVyhral si, %s!\n", meno);
                strcpy(g_vitaz_meno, meno);
                break;
            }

            na_tahu = pocitac;
        }
        else {
            // tah pocitaca
            printf("\nPocitac premysla...\n");

            int volne = 0;
            for (int i = 0; i < celkovy_pocet; i++) {
                if (pole[i] == ' ') {
                    volne++;
                }
            }

            // vyberie nahodne jedno z volnych policok
            int nahodne = rand() % volne;
            for (int i = 0; i < celkovy_pocet; i++) {
                if (pole[i] == ' ') {
                    if (nahodne == 0) {
                        pole[i] = pocitac;
                        g_pocet_tahov++;
                        printf("Pocitac vybral policko %d.\n", i + 1);
                        break;
                    }
                    nahodne--;
                }
            }

            if (skontroluj_vyhru(velkost_hry, pocet_vyhernych, pole, pocitac)) {
                plocha(velkost_hry, pole);
                printf("\nVyhral pocitac!\n");
                strcpy(g_vitaz_meno, "Pocitac");
                break;
            }

            na_tahu = hrac;
        }

        if (je_remiza(celkovy_pocet, pole)) {
            plocha(velkost_hry, pole);
            printf("\nRemiza! Vsetky policka su plne.\n");
            break;
        }
    }
}
