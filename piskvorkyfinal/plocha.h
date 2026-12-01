#pragma once

#include "spolocne.h"

void plocha(int velkost_hry, char* pole);
bool skontroluj_vyhru(int velkost_hry, int pocet_vyhernych, char* pole, char hrac);
bool je_remiza(int celkovy_pocet, char* pole);
