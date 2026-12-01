#include "skore.h"

// zapise vitaza do suboru skore.txt
void uloz_skore(char* meno, int pocet_tahov, int mod, int velkost_hry, int pocet_vyhernych) {
    FILE* subor = fopen("skore.txt", "a");
    if (subor == NULL) {
        printf("Chyba pri otvarani suboru!\n");
        return;
    }

    char nazov_modu[20];
    if (mod == 1) {
        strcpy(nazov_modu, "Singleplayer");
    }
    else if (mod == 2) {
        strcpy(nazov_modu, "Multiplayer");
    }
    else {
        strcpy(nazov_modu, "Proti algoritmu");
    }

    fprintf(subor, "Vitaz: %s | Pocet tahov: %d | Plocha: %dx%d (%d v rade) | Mod: %s\n",
        meno, pocet_tahov, velkost_hry, velkost_hry, pocet_vyhernych, nazov_modu);

    fclose(subor);
    printf("\nSkore bolo ulozene do suboru skore.txt\n");
}
