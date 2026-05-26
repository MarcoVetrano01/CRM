// File contenente la classe per la ricerca dei clienti all'interno del CRM con ricerche per nome o cognome
#include "clientmanager.h"
#include "searcher.h"
namespace ds = data_structures;

// classe per le funzioni di ricerca dei clienti all'interno del CRM, con ricerche per nome o cognome. Utilizza le regex per permettere ricerche anche parziali e case-insensitive

ds::CRM Searcher::search_by_name(vector<ds::client> crm, string name){
    // Funzione per la ricerca dei clienti per nome
    ds::CRM searched_clients;
    bool found = false;
    // definisco un pattern regex che cerca per nome e permette ricerche parziali e non sensibili a lettere maiuscole o minuscole
    regex pattern(name + ".*", regex_constants::icase);
    for (size_t i = 0; i < crm.size(); i++){
        
        // controllo se ogni utente della lista corrisponde al pattern e se si lo aggiungo a un CRM temporaneo, 
        // dove salvo anche l'indice del cliente nel CRM originale per poterlo modificare o eliminare in seguito se necessario 
        // senza doverlo ricercare
        if (regex_search(crm[i].name, pattern)){
            found = true;
            searched_clients.index_client.push_back(i);
            searched_clients.clients.push_back(crm[i]);
        }
    }
    // se nessun cliente corrisponde alla ricerca viene stampato un messaggio di errore
    if (!found){
        cout << "Nessun cliente trovato con il nome inserito" << endl;
    }
    return searched_clients;
}

ds::CRM Searcher::search_by_surname(vector<ds::client> crm, string surname){
    // Funzione con la stessa logica di search_by_name ma per la ricerca dei clienti per cognome
    bool found = false;
    ds::CRM searched_clients;
    regex pattern(surname + ".*", regex_constants::icase);
    for (size_t i = 0; i < crm.size(); i++){
                    
        if (regex_search(crm[i].surname, pattern)){
            found = true;
            searched_clients.index_client.push_back(i);
            searched_clients.clients.push_back(crm[i]);
        }
    }
    if (!found){
        cout << "Nessun cliente trovato con il cognome inserito" << endl;
    }
    return searched_clients;
}

