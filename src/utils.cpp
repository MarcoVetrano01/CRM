//File contenente funzioni di utilità

#include <limits>
#include <bits/stdc++.h>
#include "utils.h"

void Utils::clean_buffer(){
    // Funzione per pulire il buffer dopo ogni input, per evitare problemi di lettura
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
void Utils::pulisci_schermo() {
    // Funzione per pulire il terminale, viene chiamata per non lasciare confusione e rendere più leggibile tutto
    std::cout << "\033[2J";
}

