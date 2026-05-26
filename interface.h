#pragma once

#include "interface.h"
#include "clientmanager.h"
#include "searcher.h"
#include "importer.h"

class Interface{
    private:
        ClientManager cm;
        Searcher searcher;
        Importer importer;
        Request r;
        Utils u;
        vector <ds::client> crm_system;
        size_t check_index(vector<ds::client> crm_system, string messaggio);
    public:
        Interface();
        void start();
};