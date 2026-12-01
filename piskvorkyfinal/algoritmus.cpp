#include "algoritmus.h"
#include "plocha.h"
#include "vstup.h"

// zisti ci je vedla policka nejaky znak
// na velkej ploche nema zmysel skusat policka daleko od ostatnych, bolo by to strasne pomale
bool ma_suseda(int velkost_hry, char* pole, int index) {
    if (velkost_hry <= 4) {
        return true; // na malej ploche skusame vsetko
    }

    int riadok = index / velkost_hry;
    int stlpec = index % velkost_hry;

    for (int r = riadok - 1; r <= riadok + 1; r++) {
        for (int s = stlpec - 1; s <= stlpec + 1; s++) {
            if (r >= 0 && r < velkost_hry && s >= 0 && s < velkost_hry) {
                if (pole[r * velkost_hry + s] != ' ') {
                    return true;
                }
            }
        }
    }
    return false;
}

// minimax s alpha-beta orezavanim
int minimax(int velkost_hry, int pocet_vyhernych, int celkovy_pocet, char* pole, int hlbka, int max_hlbka,
            bool jeMax, char bot, char hrac, int alpha, int beta) {

    if (skontroluj_vyhru(velkost_hry, pocet_vyhernych, pole, bot)) {
        return 1000 - hlbka; // rychlejsia vyhra je lepsia
    }
    if (skontroluj_vyhru(velkost_hry, pocet_vyhernych, pole, hrac)) {
        return -1000 + hlbka; // neskorsia prehra je lepsia
    }
    if (je_remiza(celkovy_pocet, pole) || hlbka >= max_hlbka) {
        return 0;
    }

    if (jeMax) {
        int najlepsi = -10000;
        for (int i = 0; i < celkovy_pocet; i++) {
            if (pole[i] == ' ' && ma_suseda(velkost_hry, pole, i)) {
                pole[i] = bot;
                int hodnota = minimax(velkost_hry, pocet_vyhernych, celkovy_pocet, pole, hlbka + 1, max_hlbka, false, bot, hrac, alpha, beta);
                pole[i] = ' '; // vratime spat

                if (hodnota > najlepsi) najlepsi = hodnota;
                if (hodnota > alpha) alpha = hodnota;
                if (beta <= alpha) break;
            }
        }
        return najlepsi;
    }
    else {
        int najlepsi = 10000;
        for (int i = 0; i < celkovy_pocet; i++) {
            if (pole[i] == ' ' && ma_suseda(velkost_hry, pole, i)) {
                pole[i] = hrac;
                int hodnota = minimax(velkost_hry, pocet_vyhernych, celkovy_pocet, pole, hlbka + 1, max_hlbka, true, bot, hrac, alpha, beta);
                pole[i] = ' ';

                if (hodnota < najlepsi) najlepsi = hodnota;
                if (hodnota < beta) beta = hodnota;
                if (beta <= alpha) break;
            }
        }
        return najlepsi;
    }
}

int najdi_najlepsi_tah(int velkost_hry, int pocet_vyhernych, int celkovy_pocet, char* pole, char bot, char hrac) {
    // ak je plocha prazdna, zoberie stred
    bool prazdna = true;
    for (int i = 0; i < celkovy_pocet; i++) {
        if (pole[i] != ' ') {
            prazdna = false;
        }
    }
    if (prazdna) {
        return (velkost_hry / 2) * velkost_hry + velkost_hry / 2;
    }

    // ak moze hned vyhrat tak vyhra
    for (int i = 0; i < celkovy_pocet; i++) {
        if (pole[i] == ' ') {
            pole[i] = bot;
            bool vyhra = skontroluj_vyhru(velkost_hry, pocet_vyhernych, pole, bot);
            pole[i] = ' ';
            if (vyhra) return i;
        }
    }

    // ak by hrac dalsim tahom vyhral, zablokuje ho
    for (int i = 0; i < celkovy_pocet; i++) {
        if (pole[i] == ' ') {
            pole[i] = hrac;
            bool vyhra = skontroluj_vyhru(velkost_hry, pocet_vyhernych, pole, hrac);
            pole[i] = ' ';
            if (vyhra) return i;
        }
    }

    // hlbka podla velkosti, 3x3 prehlada celu hru
    int max_hlbka;
    if (velkost_hry == 3) {
        max_hlbka = 9;
    }
    else if (velkost_hry == 4) {
        max_hlbka = 5;
    }
    else {
        max_hlbka = 3;
    }

    int najlepsia_hodnota = -10000;
    int najlepsi_tah = -1;

    for (int i = 0; i < celkovy_pocet; i++) {
        if (pole[i] == ' ' && ma_suseda(velkost_hry, pole, i)) {
            pole[i] = bot;
            int hodnota = minimax(velkost_hry, pocet_vyhernych, celkovy_pocet, pole, 1, max_hlbka, false, bot, hrac, -10000, 10000);
            pole[i] = ' ';

            if (hodnota > najlepsia_hodnota) {
                najlepsia_hodnota = hodnota;
                najlepsi_tah = i;
            }
        }
    }
    return najlepsi_tah;
}

// hra proti algoritmu, pocitac zacina ako X
void hraAlgoritmus(int velkost_hry, int pocet_vyhernych, int celkovy_pocet, char* pole) {
    char meno[50];
    char hrac = 'O';
    char bot = 'X';
    char na_tahu = 'X';

    printf("\n=== HRA PROTI ALGORITMU ===\n");
    printf("Zadaj svoju prezyvku: ");
    nacitaj_meno(meno);
    printf("Pocitac zacina ako X, ty hras za O.\n\n");

    while (1) {
        plocha(velkost_hry, pole);

        if (na_tahu == bot) {
            printf("\nAlgoritmus premysla...\n");
            int tah = najdi_najlepsi_tah(velkost_hry, pocet_vyhernych, celkovy_pocet, pole, bot, hrac);
            pole[tah] = bot;
            g_pocet_tahov++;
            printf("Pocitac vybral policko %d.\n", tah + 1);

            if (skontroluj_vyhru(velkost_hry, pocet_vyhernych, pole, bot)) {
                plocha(velkost_hry, pole);
                printf("\nVyhral algoritmus!\n");
                strcpy(g_vitaz_meno, "Pocitac(Bot)");
                break;
            }

            na_tahu = hrac;
        }
        else {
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

            na_tahu = bot;
        }

        if (je_remiza(celkovy_pocet, pole)) {
            plocha(velkost_hry, pole);
            printf("\nRemiza!\n");
            break;
        }
    }
}
