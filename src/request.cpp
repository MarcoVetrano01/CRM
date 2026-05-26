// File contenente la classe per la gestione delle richieste all'utente da tastiera
#include <fstream>
#include <vector>
#include <fstream>
#include <bits/stdc++.h>

#include "utils.h"
#include "data_structure.h"
#include "validator.h"
#include "request.h"

namespace fs = std::filesystem;
namespace ds = data_structures;


// Classe per la gestione delle richieste all'utente da tastiera, contiene i metodi per richiedere i dati necessari per 
// creare clienti, contratti e appuntamenti
ds::calendar_date Request::valid_date_loop(){
    // Funzione la gestione delle richieste delle date per appuntamenti e contratti. Controlla che la data inserita sia valida
    // assicurandosi che la data esista realmente
    ds::calendar_date day;
    char slash1, slash2;
    // Richiesta della data in formato gg/mm/aaaa
    cout << "Inserisci la data dell'evento in formato gg/mm/aaaa: " << endl;

    // Richiedo la data in loop se la data non è valida o se uno dei separatori non è uno slash
    // inoltre si assicura che il tipo di dati inserito sia corretto
    cin >> day.day >> slash1 >> day.month >> slash2 >> day.year;
    while (cin.fail() || slash1 != '/' || slash2 != '/' || !v.validate_date(day)){
        u.clean_buffer();
        cout << "Input non valido, inserisci la data in formato gg/mm/aaaa: " << endl;
        cin >> day.day >> slash1 >> day.month >> slash2 >> day.year;
    }
    u.clean_buffer();
    return day;
}

ds::hour_minute Request::valid_time_loop(){
    // Funzione per la gestione delle richieste degli orari degli appuntamenti
    ds::hour_minute t;
    char separator;
    cout << "Inserisci l'orario dell'appuntamento in formato hh:mm : " << endl;

    // Continua a richiedere in loop l'orario se l'orario non è corretto o se il separatore non è ":". inoltre si assicura
    // che i dati inseriti siano del tipo corretto
    cin >> t.hour >> separator >> t.minute;
    while (cin.fail() || separator != ':' || !v.validate_time(t)){
        u.clean_buffer();
        cout << "Input non valido, inserisci l'orario in formato hh:mm " << endl;
        cin >> t.hour >> separator >> t.minute;
    }
    return t;
}


string Request::request_name(){
    // Funzione per la richiesta del nome, richiede il nome da tastiera e ne valida la formattazione
    string name;
    cout << "Inserisci il nome del cliente: " << endl;
    cin >> name;

    // controlla che il nome sia valido, sennò continua a richiederlo
    while (!v.validate_name(name)){
        cout << "Il nome inserito non è valido, inserisci un nome composto solo da lettere: " << endl;
        cin >> name;
        u.clean_buffer();
    }
    return name;
}
string Request::request_surname(){
    // Funzione per la richiesta del cognome, richiede il cognome da tastiera e ne valida la formattazione
    string surname;
    cout << "Inserisci il cognome del cliente: " << endl;
    cin >> surname;
    // controlla che il cognome sia valido, sennò continua a richiederlo
    while (!v.validate_surname(surname)){
        cout << "Il cognome inserito non è valido, inserisci un cognome composto solo da lettere: " << endl;
        cin >> surname;
        u.clean_buffer();
    }
    return surname;
}

string Request::request_email(vector<ds::client> crm){
    // Funzione per le richieste di email da tastiera con controlli della formattazione e dell'unicità dell'email all'interno 
    // del CRM
    string email;
    cout << "Inserisci l'email del cliente: " << endl;
    cin >> email;
    // Controllo che l'email sia valida e unica, sennò continua a richiederla
    while (!v.validate_email(crm, email)){
        cout << "L'email inserita non è valida, inserisci un'email valida: " << endl;
        cin >> email;
        u.clean_buffer();
    }
    return email;
}

string Request::request_mobile(vector<ds::client> crm){
    // Funzione per gestire le richieste dei numeri di cellulare con controlli di formattazione e unicità all'interno del CRM
    string mobile;
    cout << "Inserisci il numero di telefono del cliente: " << endl;
    cin >> mobile;
    // controlla che il numero di telefono sia valido e unico, sennò continua a richiederlo
    while (!v.validate_mobile(crm, mobile)){
        cout << "Il numero di telefono inserito non è valido, inserisci un numero di telefono valido: " << endl;
        cin >> mobile;
        u.clean_buffer();
    }
    return mobile;
}

string Request::request_date(){
    // Funzione per gestire la validazione della data in loop, finché l'utente non inserisce una data valida
    string gg, mm, aaaa, date_contract;
    ds::calendar_date date = valid_date_loop();

    // trasforma le date validate in oggetti stringa per poterle salvare nei contratti e negli appuntamenti 
    // e sui file in maniera comoda, aggiungendo eventuali 0 davanti a giorni, mesi o anni composti da un solo numero o da meno di 4 numeri per gli anni
    gg = to_string(date.day);
    mm = to_string(date.month);
    aaaa = to_string(date.year);
    if (gg.length() == 1){
        gg = "0" + gg;
    }
    if (mm.length() == 1){
        mm = "0" + mm;
    }
    if (aaaa.length() != 4){
        aaaa = string(4 - aaaa.length(), '0') + aaaa;
    }
    date_contract = gg + "/" + mm + "/" + aaaa;
    return date_contract;
}

string Request::request_time(){
    // Funzione per gestire la validazione dell'orario in loop, finché l'utente non inserisce un orario valido
    // funziona con la stessa logica della funzione delle date
    ds::hour_minute t = valid_time_loop();

    string hh = to_string(t.hour);
    string mm = to_string(t.minute);
    if (hh.length() == 1){
        hh = "0" + hh;
    }
    if (mm.length() == 1){
        mm = "0" + mm;
    }
    string time = hh + ":" + mm;
    return time;
}


