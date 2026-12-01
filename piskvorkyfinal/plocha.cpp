#include "plocha.h"

// vykreslenie plochy
void plocha(int velkost_hry, char* pole) {
    int celkovy_pocet = velkost_hry * velkost_hry;
    int cislo = 1;

    for (int riadok = 0; riadok < velkost_hry; riadok++) {
        for (int stlpec = 0; stlpec < velkost_hry; stlpec++) {
            int index = cislo - 1;

            if (celkovy_pocet < 100) {
                // plocha do 9x9, cisla maju 2 cifry
                if (pole[index] == 'X' || pole[index] == 'O') {
                    printf("| %c", pole[index]);
                }
                else if (cislo < 10) {
                    printf("|0%d", cislo);
                }
                else {
                    printf("|%d", cislo);
                }
            }
            else {
                // vacsia plocha, cisla maju 3 cifry
                if (pole[index] == 'X' || pole[index] == 'O') {
                    printf("|  %c", pole[index]);
                }
                else if (cislo < 10) {
                    printf("|00%d", cislo);
                }
                else if (cislo < 100) {
                    printf("|0%d", cislo);
                }
                else {
                    printf("|%d", cislo);
                }
            }
            cislo++;
        }
        printf("|\n");
    }
}

// kontrola vyhry v 4 smeroch
bool skontroluj_vyhru(int velkost_hry, int pocet_vyhernych, char* pole, char hrac) {
    // vodorovne
    for (int riadok = 0; riadok < velkost_hry; riadok++) {
        int pocet = 0;
        for (int stlpec = 0; stlpec < velkost_hry; stlpec++) {
            if (pole[riadok * velkost_hry + stlpec] == hrac) {
                pocet++;
                if (pocet == pocet_vyhernych) return true;
            }
            else {
                pocet = 0;
            }
        }
    }

    // zvisle
    for (int stlpec = 0; stlpec < velkost_hry; stlpec++) {
        int pocet = 0;
        for (int riadok = 0; riadok < velkost_hry; riadok++) {
            if (pole[riadok * velkost_hry + stlpec] == hrac) {
                pocet++;
                if (pocet == pocet_vyhernych) return true;
            }
            else {
                pocet = 0;
            }
        }
    }

    // uhlopriecky zlava doprava (\)
    for (int riadok = 0; riadok <= velkost_hry - pocet_vyhernych; riadok++) {
        for (int stlpec = 0; stlpec <= velkost_hry - pocet_vyhernych; stlpec++) {
            bool zhoda = true;
            for (int krok = 0; krok < pocet_vyhernych; krok++) {
                if (pole[(riadok + krok) * velkost_hry + (stlpec + krok)] != hrac) {
                    zhoda = false;
                    break;
                }
            }
            if (zhoda) return true;
        }
    }

    // uhlopriecky sprava dolava (/)
    for (int riadok = 0; riadok <= velkost_hry - pocet_vyhernych; riadok++) {
        for (int stlpec = pocet_vyhernych - 1; stlpec < velkost_hry; stlpec++) {
            bool zhoda = true;
            for (int krok = 0; krok < pocet_vyhernych; krok++) {
                if (pole[(riadok + krok) * velkost_hry + (stlpec - krok)] != hrac) {
                    zhoda = false;
                    break;
                }
            }
            if (zhoda) return true;
        }
    }

    return false;
}

// remiza = vsetky policka su plne
bool je_remiza(int celkovy_pocet, char* pole) {
    for (int i = 0; i < celkovy_pocet; i++) {
        if (pole[i] == ' ') {
            return false;
        }
    }
    return true;
}
