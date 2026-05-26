#pragma once
#include <bits/stdc++.h> 

using namespace std;

// Header file per il namespace in cui definisco la struttura dati del CRM, dei clienti e dei contratti

namespace data_structures{

    // Nella struttura dati dei contratti inserisco un ID univoco, l'ID del cliente a cui è associato, la data del contratto
    // una descrizione ed il nome del file .txt in cui è salvato il contratto

    struct calendar_date{
        int day;
        int month;
        int year;
    };

    struct hour_minute{
        int hour;
        int minute;
    };

    struct contract{
        string contract_id;
        string client_id;
        string date_contract;
        string document_txt;
        string description;
    };

    // Nella struttura dati degli appuntamenti inserisco un ID univoco, l'ID del cliente a cui è associato, la data e l'orario 
    // dell'appuntamento, con una breve descrizione. Gli ID univoci vengono utilizzati per caricare e scaricare i dati in quanto 
    // sto evitando di utilizzare file JSON o database, quindi ho creato una simil struttura relazionale
    struct appointment{
        string appointment_id;
        string client_id;
        string date_appointment;
        string time;
        string description;
    };

    // Nella struttura dati dei clienti inserisco l'ID univoco, nome, cognome, email, numero di telefono e due vettori contenenti
    // gli contratti e appuntamenti associati al cliente
    struct client {
        string client_id;
        string name;
        string surname;
        string email;
        string mobile;
        vector<contract> contracts;
        vector<appointment> appointments;
    };

    // Nella struttura dati del CRM inserisco un vettore dei clienti e un vettore di indice dei clienti. Questo generalmente sarà vuoto,
    // viene sfruttato solo quando faccio le ricerche per velocizzare l'accesso ai dati 
    struct CRM{
        vector<int> index_client = {};
        vector<client> clients = {};
    };

};