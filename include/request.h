#pragma once
#include <bits/stdc++.h>

#include "data_structure.h"
#include "validator.h"
#include "utils.h"
namespace fs = std::filesystem;
namespace ds = data_structures;

class Request{
    // Classe per la gestione delle richieste all'utente da tastiera, contiene i metodi per richiedere i dati necessari per 
    // creare clienti, contratti e appuntamenti
    private:
        Validator v;
        Utils u;
        ds::calendar_date valid_date_loop();
        ds::hour_minute valid_time_loop();
    public:
        string request_name();
        string request_surname();
        string request_email(vector<ds::client> crm);
        string request_mobile(vector<ds::client> crm);
        string request_date();
        string request_time();
        
};