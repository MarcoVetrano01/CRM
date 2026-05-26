// File contenente l'interfaccia utente, con il menù principale e un gestore che controlla le scelte dell'utente e richiama le funzioni necessarie per eseguire le operazioni richieste. Qui viene salvato il CRM in un vettore di clienti e vengono gestite le importazioni e le esportazioni dei dati.
#include "interface.h"
#include "clientmanager.h"
#include "searcher.h"
#include "importer.h"


// Il costruttore, che importa i dati salvati nei file txt all'avvio del programma
Interface::Interface(){
    crm_system = importer.import_from_txt();
}

size_t Interface::check_index(vector<ds::client> crm_system, string messaggio){
    // Funzione per gestire gli indici delle scelte fatte dall'utente
    size_t index;
    u.pulisci_schermo();
    cout << "Ecco la lista dei clienti: " << endl;
    cm.get_clients(crm_system);
    cout << messaggio << endl;
    cin >> index;
    while (cin.fail() || index > crm_system.size()){
        cout << "Input non valido, inserisci un numero intero contenuto nella lista." << endl;
        u.clean_buffer();
        cin >> index;
    }
    return index;
}

void Interface::start(){
    // Funzione per gestire l'interfaccia utente
    int choice;
    size_t index, search_choice;
    ds::client new_client;
    string search_string, messaggio;
    CRM crm_found;
    while (true){
        // Pulisco lo schermo all'inizio di ogni ciclo del menù principale per una migliore visualizzazione
        u.pulisci_schermo();
        // Stampo il menù principale con le scelte e chiedo all'utente cosa vuole fare
        cout << "Benvenuto nel CRM per le assicurazioni, cosa vuoi fare? Inserisci il numero corrispondente: " << endl;
        cout << "1. Aggiungi cliente" << endl;
        cout << "2. Mostra e modifica clienti" << endl;
        cout << "3. Rimuovi cliente" << endl;
        cout << "4. Cerca cliente" << endl;
        cout << "5. Esci" << endl;
        cin >> choice;
        u.clean_buffer();
        switch(choice){
            case 1:
            // caso 1 per l'aggiunta di un nuovo cliente, viene chiamata la funzione add_client che restituisce un cliente creato con i dati richiesti all'utente da tastiera e lo aggiunge al CRM
                new_client = cm.add_client(crm_system);
                crm_system.push_back(new_client);
                u.pulisci_schermo();
                break;
            case 2:
            // caso 2 per mostrare la lista dei clienti e modificare uno di essi, viene richiesto quale cliente si voglia modificare e viene chiamata la funzione modify_client che restituisce il cliente modificato e lo sostituisce a quello originale nel CRM
                messaggio = "Seleziona un cliente per mostrarne i dettagli o modificarlo inserendo l'indice corrispondente: ";
                index = check_index(crm_system, messaggio);
                
                if (index == crm_system.size()){
                    break;
                }
                else{
                    crm_system[index] = cm.modify_client(crm_system[index], crm_system);
                    break;
                }
                
            case 3:
            // caso 3 per rimuovere un cliente, viene richiesto quale cliente si voglia eliminare e viene chiamata la funzione remove_client che restituisce il CRM senza il cliente eliminato e lo sostituisce al CRM originale
                messaggio = "Seleziona un cliente per eliminarlo inserendo l'indice corrispondente: ";
                index = check_index(crm_system, messaggio);
                if (index == crm_system.size()){
                    break;
                }
                else{
                    crm_system = cm.remove_client(crm_system, index);
                    cout << "Cliente eliminato con successo" << endl;
                    break;
                }
            case 4:
            // caso 4 per la ricerca di un cliente, viene chiesto all'utente se voglia cercare per nome o per cognome e viene chiamata la funzione di ricerca corrispondente che restituisce un CRM temporaneo con i clienti trovati e i loro indici nel CRM originale per poterli modificare o eliminare in seguito se necessario
                cout << "Come vuoi effettuare la ricerca? Inserisci il numero corrispondente: " << endl;
                cout << "1. Per nome" << endl;
                cout << "2. Per cognome" << endl;
                cout << "3. Indietro" << endl;
                cin >> search_choice;
                switch(search_choice){
                    case 1:
                        // Attivo il metodo per la ricerca per nome che restituisce un CRM temporaneo con i clienti trovati e i loro indici nel
                        // CRM di partenza
                        search_string = r.request_name();
                        u.clean_buffer();
                        crm_found = searcher.search_by_name(crm_system, search_string);
                        break;
                    case 2:
                        // case 2 fa la stessa cosa del primo ma cercando per cognome
                        search_string = r.request_surname();
                        u.clean_buffer();
                        crm_found = searcher.search_by_surname(crm_system, search_string);
                        break;
                    case 3:
                        // case 3 per tornare indietro al menu principale. Qui si setta una variabile is_back per uscire per uscire dallo switch
                        // con un break, sennò tutte le operazioni successive alla ricerca verrebbero eseguite (compresa l'uscita dal programma)
                        u.pulisci_schermo();
                        break;
                    default:
                        cout << "Scelta non valida, impossibile eseguire la ricerca" << endl;
                
                }
                if (crm_found.clients.size() == 0){
                    // se nessun cliente è stato trovato viene stampato un messaggio di errore dalle funzioni di ricerca
                    // e si chiude lo switch
                    break;
                }
                // sennò si mostrano le possibili operazioni da fare sui clienti trovati
                cout << "Dei clienti sono stati trovati!" << endl;
                cout << "\nVuoi fare mostrare, modificare o eliminare uno dei clienti trovati? Inserisci il numero corrispondente: " << endl;
                
                cout << "1. Mostra dettagli e modifica cliente" << endl;
                cout << "2. Rimuovi cliente" << endl;
                cout << "3. Nessuna operazione, torna al menu principale" << endl;
                cin >> search_choice;
                u.clean_buffer();
                switch(search_choice){
                    case 1:
                        // nel primo caso richiedo quale dei clienti si voglia modificare
                        messaggio = "Quale cliente vuoi mostrare o modificare? Inserisci l'indice corrispondente: ";
                        search_choice = check_index(crm_found.clients, messaggio);
                        if(search_choice == crm_found.clients.size()){
                            break;
                        }
                        else{
                            // sennò individuo il cliente da modificare nel crm originale tramite l'indice salvato nel crm temporaneo
                            // e lo vado a modificare utilizzando il solito metodo modify_client
                            index = crm_found.index_client[search_choice];
                            crm_system[index] = cm.modify_client(crm_system[index], crm_system);
                            break;
                        }
                    case 2:
                        // il caso 2 viene utilizzato per rimuovere uno dei clienti trovati, la logica è la stessa del caso 1
                        messaggio = "Quale cliente vuoi rimuovere? Inserisci l'indice corrispondente: ";
                        index = check_index(crm_found.clients, messaggio);
                        if (index == crm_found.clients.size()){
                            break;
                        }
                        else{
                            index = crm_found.index_client[index];
                            crm_system = cm.remove_client(crm_system, index);
                            break;
                        }
                    case 3:
                        // case 3 per tornare al menu principale. 
                        u.pulisci_schermo();
                        break;
                    default:
                        cout << "Scelta non valida, impossibile eseguire l'operazione" << endl;
                }
                break;
            case 5:
                // Esci ed esporta i dati
                importer.export_to_txt(crm_system);
                return;
            default:
                cout << "Scelta non valida. Riprova." << endl;
        }
    }
}
