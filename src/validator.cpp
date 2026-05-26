//File contenente la classe validatrice per gli input dell'utente

#include <regex>
#include <vector>
#include <bits/stdc++.h> 
#include "data_structure.h"
#include "validator.h"

namespace ds = data_structures;


bool Validator::is_unique_email(vector<ds::client> clients, string email){
    // Funzione per controllare che l'email inserita non esista già associata ad un altro cliente
    for (size_t i = 0; i < clients.size(); i++){
        if (clients[i].email == email){
            cout << "L'email inserita è già associata al cliente " << clients[i].name << " " << clients[i].surname << endl;
            return false;
        }
    }
    return true;
}

bool Validator::is_unique_mobile(vector<ds::client> clients, string mobile){
    // Funzione per controllare che il numero di telefono inserito non sia già associato ad un altro cliente
    for (size_t i = 0; i < clients.size(); i++){
        if (clients[i].mobile == mobile){
            cout << "Il numero di telefono inserito è già associato al cliente " << clients[i].name << " " << clients[i].surname << endl;
            return false;
        }
    }
    return true;
}

bool Validator::validate_email(vector<ds::client> clients, string email){
    // Funzione per controllare che l'email abbia la formattazione corretta
    
    string user, domain, extension, domain_extension;
    // Separo la parte user dalla parte domain e controllo che ci sia almeno una chiocciola e ne salvo l'indice se presente
    size_t index = email.find('@');
    if (index == string::npos) {
        return false;
    }
    else{
        // se la chiocciola è presente, salvo la parte user e la parte domain_extension 
        // (che contiene sia il dominio che l'estensione)

        user = email.substr(0, index);
        domain_extension = email.substr(index + 1);

        // Separo la parte del dominio dall'estensione e controllo che ci sia almeno un punto, e ne salvo l'indice in caso
        size_t index_dot = domain_extension.find('.');
        if (index_dot == string::npos) {
            return false;
        }
        else{
            // se il punto è presente, salvo la parte del dominio e la parte dell'estensione
            domain = domain_extension.substr(0, index_dot);
            extension = domain_extension.substr(index_dot + 1);
        }
    }

    // Controllo che user, domain ed extension non siano vuoti o che l'estensione sia più lunga di 3 caratteri
    if (user.empty() || domain.empty() || extension.empty() || extension.size() > 3) {
        return false;
    }

    // Controllo che non ci siano caratteri non validi all'interno di user, domain ed extension
    // definisco dei pattern regex per user, domain ed extension e controllo che rispettino i pattern
    regex pattern_user("^[a-zA-Z0-9._-]+$");
    regex pattern_domain("^[a-z]+$");
    regex pattern_extension("^[a-z]+$");
    // se all'interno dei tre pezzi di email sono presenti caratteri diversi da quelli nei rispettivi pattern, l'email non è valida
    if (!regex_search(user, pattern_user) || !regex_search(domain, pattern_domain) || !regex_search(extension, pattern_extension)) {
        return false;
    }

    // Controllo che l'email non sia già salvata sotto un altro cliente
    if (!is_unique_email(clients, email)){
        return false;
    }
    return true;
}

bool Validator::validate_mobile(vector<ds::client> clients, string mobile){
    // Funzione per validare la formattazione del numero di telefono inserito dal cliente

    // Controllo che il numero di telefono sia composto da 10 cifre
    if (mobile.size() != 10) {
        return false;
    }
    // Controllo che il numero di telefono sia composto solo da cifre
    regex pattern("^[0-9]+$");
    if (!regex_search(mobile, pattern)) {
        return false;
    }

    // Controllo che il numero di telefono non sia già salvato sotto un altro cliente
    if (!is_unique_mobile(clients, mobile)){
        return false;
    }
    return true;
}

bool Validator::validate_name(string name){
    // Funzione per validare la formattazione del nome inserito dal cliente

    // Controllo che il nome sia composto solo da lettere
    regex pattern("^[a-zA-Z]+$");
    if (!regex_search(name, pattern)) {
        return false;
    }

    // Controllo che il nome non sia vuoto
    if (name.empty()) {
        return false;
    }
    return true;
}

bool Validator::validate_surname(string surname){
    // Funzione per la validazione della formattazione del cognome inserito dal cliente

    // Controllo che il cognome sia composto solo da lettere
    regex pattern("^[a-zA-Z]+$");
    if (!regex_search(surname, pattern)) {
        return false;
    }

    // Controllo che il cognome non sia vuoto
    if (surname.empty()) {
        return false;
    }
    return true;
}

bool Validator::validate_date(ds::calendar_date gg_mm_aaaa){
    // Funzione per la validazione della formattazione della data inserita dal cliente, controlla che la data esista
    // in base al mese e all'anno inserito
    int gg = gg_mm_aaaa.day, mm = gg_mm_aaaa.month, aaaa = gg_mm_aaaa.year, gg_max;
    bool is_valid = true;
    
    // se il mese, il giorno o l'anno sono fuori dai range validi la data non è valida
    if (mm < 1 || mm > 12 || aaaa < 0 || gg < 1 || gg > 31){
        is_valid = false;
    }

    // se il mese è gennaio, marzo, maggio, luglio, agosto, ottobre o dicembre, il numero massimo di giorni è 31
    if (mm == 1 || mm == 3 || mm == 5 || mm == 7 || mm == 8 || mm == 10 || mm == 12){
        gg_max = 31;
    }
    // se il mese è aprile, giugno, settembre o novembre, il numero massimo di giorni è 30
    else if (mm == 4 || mm == 6 || mm == 9 || mm == 11){
        gg_max = 30;
    }
    // se il mese è febbraio, il numero massimo di giorni è 29 se l'anno è bisestile, altrimenti è 28
    else if (mm == 2){
        gg_max = check_leap(aaaa) ? 29 : 28;
    }
    // controllo che il giorno sia nel range valido in base al mese inserito
    if (gg > gg_max){
        is_valid = false;
    }

    return is_valid;
}

bool Validator::validate_time(ds::hour_minute t){
    // Funzione per la validazione della formattazione dell'orario inserito dal cliente
    int hour = t.hour, minute = t.minute;
    bool is_valid = true;
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59){
        is_valid = false;
    }
    return is_valid;
}
    
bool Validator::check_leap(int year){
    // Funzione per il controllo degli anni bisestili, utilizzata per validare le date inserite dall'utente

    if (year % 4 == 0){
        if (year % 100 == 0){
            if (year % 400 == 0){
                return true;
            }
            else{
                return false;
            }
        }
        else{
            return true;
        }
    }
    else{
        return false;
    }
}

string Validator::check_separator(string stringa){
    // Funzione per controllare che una stringa contenga il separatore "|" che può creare ambiguità nell'importazione dei dati salvati
    size_t index = stringa.find('|');
    // se il separatore è presente, lo sostituisco con un underscore
    if (index != string::npos){
        stringa[index] = '_';
    }
    return stringa;
}


