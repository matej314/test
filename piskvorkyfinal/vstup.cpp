#include "vstup.h"

// vymaze zvysok riadku, napr. ked niekto zada pismena
void vycisti_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// nacita cislo od min do max, pyta sa dokola kym to nie je spravne
int nacitaj_cislo(int min, int max) {
    int cislo;
    int vysledok;

    while (1) {
        vysledok = scanf("%d", &cislo);

        if (vysledok == EOF) {
            // koniec vstupu, inak by sa to zacyklilo
            exit(0);
        }

        if (vysledok == 1 && cislo >= min && cislo <= max) {
            return cislo;
        }

        if (vysledok != 1) {
            vycisti_buffer();
        }
        printf("Neplatna volba! Zadaj cislo od %d do %d: ", min, max);
    }
}

// nacita meno (len jedno slovo)
void nacitaj_meno(char* meno) {
    if (scanf("%49s", meno) != 1) {
        exit(0);
    }
    vycisti_buffer(); // ak niekto napise aj priezvisko tak sa zahodi
}

// nacita policko od hraca, vrati index v poli alebo -1 ked chce skoncit
int nacitaj_tah(char* meno, char symbol, int celkovy_pocet, char* pole) {
    int volba;

    while (1) {
        printf("\n%s (%c), zadaj cislo policka (0 = koniec): ", meno, symbol);

        int vysledok = scanf("%d", &volba);
        if (vysledok == EOF) {
            exit(0);
        }
        if (vysledok != 1) {
            vycisti_buffer();
            printf("Musis zadat cislo!\n");
            continue;
        }

        if (volba == 0) {
            return -1;
        }

        if (volba < 1 || volba > celkovy_pocet) {
            printf("Neplatne cislo! Zadaj 1 az %d.\n", celkovy_pocet);
            continue;
        }

        if (pole[volba - 1] != ' ') {
            printf("Policko je uz obsadene!\n");
            continue;
        }

        return volba - 1;
    }
}
