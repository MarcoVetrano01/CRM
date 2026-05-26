#pragma once
#include "clientmanager.h"

namespace ds = data_structures;

class Searcher{
    // classe per le funzioni di ricerca dei clienti all'interno del CRM, con ricerche per nome o cognome. Utilizza le regex per permettere ricerche anche parziali e case-insensitive
    public:
        ds::CRM search_by_name(vector<ds::client> crm, string name);
        ds::CRM search_by_surname(vector<ds::client> crm, string surname);
};
