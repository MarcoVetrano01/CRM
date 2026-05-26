#include <random>
#include <vector>
#include <filesystem>
#include "request.h"
#include "validator.h"
#include "utils.h"
#include "clientmanager.h"

namespace fs = std::filesystem;
namespace ds = data_structures;


string ClientManager::generate_id(){
    // Definisco un generatore di numeri interi casuali e una stringa vuota
    random_device rd;
    string id_client = "";
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, 61);
    // Definisco l'alfabeto da cui estrarre i caratteri per generare l'ID univoco e genero una stringa di 32 caratteri
    string alphabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for(int i = 0; i < 32; i++){
        id_client += alphabet[dis(gen)];
    }
    return id_client;
}

void ClientManager::create_folder(string folder_name){
    // Funzione per creare una cartella con il nome dell'ID del cliente, all'interno della cartella contracts, 
    // in cui salvare i contratti associati al cliente
    error_code ec;
    cout << folder_name << endl;
    if (fs::exists("./filesCRM/contracts/" + folder_name)){
        cout << "La cartella esiste già" << endl;
        return;
    }
    else if (fs::create_directories("./filesCRM/contracts/" + folder_name, ec)){
        cout << "Cartella creata con successo" << endl;
    }
    else{
        cout << "Errore nella creazione della cartella: " << ec.message() << endl;
    }
}

void ClientManager::get_clients(vector<ds::client> crm){
    // Funzione per mostrare la lista dei clienti all'interno del CRM
    for (size_t i = 0; i < crm.size(); i++){
        cout << i << ". " << crm[i].name << " " << crm[i].surname << endl;
    }
    cout << crm.size() << ". Indietro" << endl;
}

void ClientManager::get_contracts(ds::client c){
    // Funzione per mostrare la lista dei contratti associati ad un cliente
    u.pulisci_schermo();
    cout << "\nLista dei contratti: " << endl;
    for (size_t i = 0; i < c.contracts.size(); i++){
        cout << i << ". " << c.contracts[i].contract_id << " - " << c.contracts[i].date_contract << endl;
        cout << "Descrizione: " << c.contracts[i].description << "\n" << endl;
    }
    cout << c.contracts.size() << ". Indietro" << endl;
}

void ClientManager::get_appointments(ds::client c){
    // Funzione per mostrare la Lista degli appuntamenti associati ad un cliente
    u.pulisci_schermo();
    cout << "\nLista degli appuntamenti: " << endl;
    for (size_t i = 0; i < c.appointments.size(); i++){
        cout << i << ". " << c.appointments[i].appointment_id << " - " << c.appointments[i].date_appointment << " " << c.appointments[i].time << endl;
        cout << "Descrizione: " << c.appointments[i].description << "\n" <<endl;
    }
    cout << c.appointments.size() << ". Indietro" << endl;
}

ds::contract ClientManager::add_contract(string client_id){
    // Funzione per l'aggiunta di un nuovo contratto ad un cliente
    ds::contract new_contract;
    string document_txt, contratto; 

    cout << "Creazione nuovo contratto." << endl;

    //Inserimento dati
    new_contract.client_id = client_id;
    new_contract.contract_id = generate_id();
    new_contract.date_contract = r.request_date();

    // Inserisco il nome del file per il contratto
    cout << "Inserisci il nome del file per il contratto: " << endl;
    cin >> new_contract.document_txt;
    u.clean_buffer();
    while (fs::exists("./filesCRM/contracts/" + client_id + "/" + new_contract.document_txt)){
        cout << "Il nome del file inserito è già associato ad un altro contratto, inserisci un nome diverso: " << endl;
        cin >> new_contract.document_txt;
        u.clean_buffer();
    }
    // Controllo che i dati inseriti (che non hanno già check di questo tipo) non contengano il carattere "|" che uso come separatore nei file di testo, altrimenti potrebbero causare problemi nella lettura dei dati in futuro
    new_contract.document_txt = v.check_separator(new_contract.document_txt);
    // aggiungo l'estensione .txt al nome del file se l'utente non l'ha inserita
    if (new_contract.document_txt.find(".txt") == string::npos){
        new_contract.document_txt += ".txt";
    }

    // inserisco una breve descrizione del contratto e controllo anche qui la presenza del carattere "|"
    cout << "Se vuoi inserisci la descrizione del contratto: " << endl;
    getline(cin, new_contract.description);
    new_contract.description = v.check_separator(new_contract.description);

    // creo la cartella per il cliente se non esiste già
    create_folder(new_contract.client_id);
    // Apro il file del contratto e ne controllo l'apertura
    ofstream file("./filesCRM/contracts/" + new_contract.client_id + "/" + new_contract.document_txt);
    if (!file.is_open()) {
        cout << "Errore nell'apertura del file." << endl;
        return new_contract;
    }
    // Richiedo all'utente cosa vuole scrivere sul contratto
    cout << "Inserisci il contenuto del contratto: " << endl;

    getline(cin, contratto);
    file << contratto << endl;
    file.close();
    //u.clean_buffer();
    cout << "Contratto salvato con successo" << endl;
    return new_contract;
}

ds::appointment ClientManager::add_appointment(){
    // funzione per l'aggiunta degli appuntamenti

    ds::appointment new_appointment;
    // aggiungo i vari dettagli
    new_appointment.appointment_id = generate_id();
    new_appointment.date_appointment = r.request_date();
    new_appointment.time = r.request_time();
    u.clean_buffer();
    cout << "Se vuoi inserisci una descrizione per l'appuntamento: " << endl;
    getline(cin, new_appointment.description); 
    // controllo che la descrizione dell'appuntamento non contenga il separatore "|"
    new_appointment.description = v.check_separator(new_appointment.description);

    return new_appointment;
}

ds::client ClientManager::add_client(vector<ds::client> crm){

    //funzione per l'aggiunta dei clienti
    ds::client new_client;
    new_client.client_id = generate_id();
    new_client.name = r.request_name();
    new_client.surname = r.request_surname();
    new_client.email = r.request_email(crm);
    new_client.mobile = r.request_mobile(crm);
    return new_client;
}

vector<ds::client> ClientManager::remove_client(vector<ds::client> crm, size_t index){
    // Funzione per la rimozione di un cliente dal CRM. Quando un cliente viene rimosso vengono rimossi anche tutti i contratti
    // ad esso associati e le cartelle in cui sono salvati i contratti
    if (index < crm.size()){
        // Eliminazione della cartella del cliente
        if (crm[index].contracts.size() > 0){
            fs::remove_all("./filesCRM/contracts/" + crm[index].client_id);
        }
        // Eliminazione del cliente dal CRM. Faccio lo swap con l'ultimo cliente del vettore per evitare di lasciare buchi o dover
        // spostare tutto
        swap(crm[index], crm[crm.size() - 1]);
        crm.pop_back();
    }
    else{
        cout << "Indice non valido, impossibile rimuovere il cliente" << endl;
    }
    return crm;
}

ds::client ClientManager::remove_contract(ds::client c, size_t index){
    // Funzione per l'eliminazione di un contratto associato ad un cliente. Quando un contratto viene rimosso, anche il file
    // ad esso associato viene eliminato
    if (index < c.contracts.size()){
        string filename = c.contracts[index].document_txt;
        fs::remove("./filesCRM/contracts/" + c.client_id + "/" + filename);
        swap(c.contracts[index], c.contracts[c.contracts.size() - 1]);
        c.contracts.pop_back();
    }
    else{
        cout << "Indice non valido, impossibile rimuovere il contratto" << endl;
    }
    return c;
}

ds::client ClientManager::remove_appointment(ds::client c, size_t index){
    // Funzione per l'eliminazione di un appuntamento associato ad un cliente
    if (index < c.appointments.size()){
        swap(c.appointments[index], c.appointments[c.appointments.size() - 1]);
        c.appointments.pop_back();
    }
    else{
        cout << "Indice non valido, impossibile rimuovere l'appuntamento" << endl;
    }
    return c;
}

ds::client ClientManager::modify_client(ds::client c, vector<ds::client> crm){

    int choice, second_choice;
    size_t index_second_choice;
    ds::appointment new_appointment;
    
    // Funzione per la modifica dei dati di un cliente.
    // Mostro prima i dettagli del cliente selezionato
    cout << "Dettagli Cliente: \n" << endl;
    cout << "Nome e Cognome: " << c.name << " " << c.surname << endl;
    cout << "Email: " << c.email << endl;
    cout << "Numero di telefono: " << c.mobile << endl;
    cout << "Contratti: " << c.contracts.size() << endl;
    cout << "Appuntamenti: " << c.appointments.size() << endl;
    cout << "Cosa vuoi modificare del cliente? Inserisci il numero corrispondente: " << endl;
    cout << "1. Dettagli anagrafici" << endl;
    cout << "2. Contatti" << endl;
    cout << "3. Contratti" << endl;
    cout << "4. Appuntamenti" << endl;
    cout << "5. Nessuna modifica" << endl;

    cin >> choice;
    u.clean_buffer();
    switch(choice){
        case 1:
            // se viene scelto 1 viene chiamata la funzione per la modifica del nome e del cognome (con validazione della formattazione)
            c.name = r.request_name();
            c.surname = r.request_surname();
            break;
        case 2:
        // caso 2 per la modifica dei contatti, viene chiesto all'utente se voglia modificare l'email o il numero di telefono e vengono chiamate le funzioni corrispondenti con validazione della formattazione e dell'unicità all'interno del CRM
            cout << "Cosa vuoi modificare? Inserisci il numero corrispondente: " << endl;
            cout << "1. Email" << endl;
            cout << "2. Numero di telefono" << endl;
            cout << "3. Nessuna modifica" << endl;
            cin >> second_choice;
            
            u.clean_buffer();
            switch (second_choice){
                case 1:
                    // caso 1 per la modifica dell'email, con validazione della formattazione e dell'unicità all'interno del CRM
                    c.email = r.request_email(crm);
                    break;
                case 2:
                    // caso 2 per la modifica del numero di telefono, con validazione della formattazione e dell'unicità all'interno del CRM
                    c.mobile = r.request_mobile(crm);
                    break;
                case 3:
                    // caso 3 per non fare nessuna modifica e tornare indietro
                    break;
                default:
                    cout << "Scelta non valida, impossibile modificare i contatti" << endl;
            }
            break;
        case 3:
            // caso 3 per la modifica dei contratti associati al cliente.
            cout << "Cosa vuoi fare? Inserisci l'indice corrispondente: " << endl;
            cout << "1. Aggiungi un contratto" << endl;
            cout << "2. Modifica un contratto" << endl;
            cout << "3. Elimina un contratto" << endl;
            cout << "4. Nessuna modifica" << endl;
            cin >> second_choice;

            u.clean_buffer();
            switch(second_choice){
                case 1:
                    // caso 1 per l'aggiunta di un nuovo contratto al cliente
                    c.contracts.push_back(add_contract(c.client_id));
                    break;
                case 2:
                    u.pulisci_schermo();
                    // caso 2 per la modifica di un contratto associato al cliente.
                    cout << "Quale contratto vuoi modificare? Inserisci l'indice corrispondente: " << endl;
                    get_contracts(c);
                    
                    cin >> index_second_choice;
                    while (cin.fail() || index_second_choice > c.contracts.size()){
                        cout << "Input non valido, inserisci un numero intero contenuto nella lista." << endl;
                        u.clean_buffer();
                        cin >> index_second_choice;
                    }
                    u.clean_buffer();
                    if (index_second_choice == c.contracts.size()){
                        break;
                    }
                    else{
                        c.contracts[index_second_choice] = modify_contract(c.contracts[index_second_choice], c.client_id);
                        break;
                    }

                case 3:
                    u.pulisci_schermo();
                    // caso 3 per l'eliminazione di un contratto associato al cliente
                    cout << "Quale contratto vuoi eliminare? Inserisci l'indice corrispondente: " << endl;
                    get_contracts(c);
                    
                    cin >> index_second_choice;
                    while (cin.fail() || index_second_choice > c.contracts.size()){
                        cout << "Input non valido, inserisci un numero intero contenuto nella lista." << endl;
                        u.clean_buffer();
                        cin >> index_second_choice;
                    }
                    u.clean_buffer();
                    if (index_second_choice == c.contracts.size()){
                        break;
                    }
                    else{
                        c = remove_contract(c, index_second_choice);
                        cout << "Contratto eliminato con successo" << endl;
                        break;
                    }
                case 4:
                    // caso 4 per non fare nessuna modifica e tornare indietro
                    break;
                default:
                    cout << "Scelta non valida, impossibile modificare i contratti" << endl;
            }
            break;
        case 4:
            // caso 4 per la modifica degli appuntamenti associati al cliente, con la stessa
            cout << "Cosa vuoi fare? Inserisci l'indice corrispondente: " << endl;
            cout << "1. Aggiungi un appuntamento" << endl;
            cout << "2. Modifica un appuntamento" << endl;
            cout << "3. Elimina un appuntamento" << endl;
            cout << "4. Nessuna modifica" << endl;
            cin >> second_choice;

            u.clean_buffer();
            switch(second_choice){
                case 1:
                    // caso 1 per l'aggiunta di un nuovo appuntamento al cliente
                    new_appointment = add_appointment();
                    new_appointment.client_id = c.client_id;
                    c.appointments.push_back(new_appointment);
                    break;
                case 2:
                    // caso 2 per la modifica di un appuntamento associato al cliente.
                    u.pulisci_schermo();
                    cout << "Quale appuntamento vuoi modificare? Inserisci l'indice corrispondente: " << endl;
                    get_appointments(c);
                    
                    cin >> index_second_choice;
                    while (cin.fail() || index_second_choice > c.appointments.size()){
                        cout << "Input non valido, inserisci un numero intero contenuto nella lista." << endl;
                        u.clean_buffer();
                        cin >> index_second_choice;
                    }
                    u.clean_buffer();
                    if (index_second_choice == c.appointments.size()){
                        break;
                    }
                    else{
                        c.appointments[index_second_choice] = modify_appointment(c.appointments[index_second_choice]);
                        break;
                    }
                case 3:
                    // caso 3 per l'eliminazione di un appuntamento associato al cliente
                    u.pulisci_schermo();
                    cout << "Quale appuntamento vuoi eliminare? Inserisci l'indice corrispondente: " << endl;
                    get_appointments(c);
                    
                    cin >> index_second_choice;
                    while (cin.fail() || index_second_choice > c.appointments.size()){
                        cout << "Input non valido, inserisci un numero intero contenuto nella lista." << endl;
                        u.clean_buffer();
                        cin >> index_second_choice;
                    }
                    u.clean_buffer();
                    if (index_second_choice == c.appointments.size()){
                        break;
                    }
                    else{
                        c = remove_appointment(c, index_second_choice);
                        cout << "Appuntamento eliminato con successo" << endl;
                        break;
                    }
                case 4:
                    // caso 4 per non fare nessuna modifica e tornare indietro
                    break;
                default:
                    cout << "Scelta non valida, impossibile modificare gli appuntamenti" << endl;
            }
            break;
        case 5:
            // caso 5 per non fare nessuna modifica e tornare indietro
            break;
        default:
            // in ogni altro caso si stampa un messaggio di errore e non viene fatta nessuna modifica
            cout << "Scelta non valida, impossibile modificare il cliente" << endl;
    }
    return c;
}

ds::contract ClientManager::modify_contract(ds::contract contract, string client_id){
    // Funzione per la modifica di un contratto associato ad un cliente

    // Apro il file del contratto in modalità lettura e ne mostro il contenuto al cliente
    ifstream file = ifstream("./filesCRM/contracts/" + client_id + "/" + contract.document_txt);
    string riga;
    int choice;
    ofstream file_app;
    ofstream file_over;
    string testo;
    string testo_over;
    // controllo che il file del contratto si apra correttamente
    if (!file.is_open()){
        cout << "Errore nell'apertura del file." << endl;
        return contract;
    }
    // mostro i dettagli del contratto
    cout << "Contenuto del contratto " << contract.document_txt << ":" << endl;
    cout << "Data: " << contract.date_contract << endl;
    cout << "------------------------" << endl;
    while (getline(file, riga)){
        cout << riga << endl;
    }
    cout << "------------------------" << endl;
    cout << "Fine contratto." << endl;
    file.close();

    // Chiedo all'utente se voglia modificare il contenuto del contratto, sovrascriverlo o eliminarlo, o se voglia tornare indietro
    cout << "Vuoi modificarlo o sovrascriverlo? Inserisci il numero corrispondente: " << endl;
    cout << "1. Modifica" << endl;
    cout << "2. Sovrascrivi" << endl;
    cout << "3. Nessuna modifica" << endl;
    
    cin >> choice;
    u.clean_buffer();
    switch (choice){
        case 1:
            // se scegli di modificare il file viene aperto in modalità append e viene chiesto all'utente di inserire il testo da aggiungere al contratto
            file_app = ofstream("./filesCRM/contracts/" + client_id + "/" + contract.document_txt, ios::app);
            if (!file_app.is_open()){
                cout << "Errore nell'apertura del file." << endl;
                return contract;
            }
            cout << "Inserisci il testo da aggiungere al contratto: " << endl;
            getline(cin, testo);
            file_app << testo << endl;
            file_app.close();
            break;
        case 2:
            // se viene scelto di sovrascrivere il file viene aperto in modalità out e viene chiesto all'utente di inserire il nuovo testo del contratto
            file_over = ofstream("./filesCRM/contracts/" + client_id + "/" + contract.document_txt);
            if (!file_over.is_open()){
                cout << "Errore nell'apertura del file." << endl;
                return contract;
            }
            cout << "Inserisci il nuovo testo del contratto: " << endl;
            getline(cin, testo_over);
            file_over << testo_over << endl;
            file_over.close();
            break;
        case 3:
            // caso 3 per non fare nessuna modifica e tornare indietro
            break;
        default:
            cout << "Scelta non valida, impossibile modificare il contratto" << endl;

    }
    return contract;
}

ds::appointment ClientManager::modify_appointment(ds::appointment app){
    // Funzione per la modifica di un appuntamento

    // Chiedo all'utente cosa voglia modificare dell'appuntamento e gestisco la scelta con switch
    cout << "Cosa vuoi modificare dell'appuntamento? Inserisci il numero corrispondente: " << endl;
    cout << "1. Data" << endl;
    cout << "2. Orario" << endl;
    cout << "3. Descrizione" << endl;
    cout << "4. Nessuna modifica" << endl;
    int choice;
    cin >> choice;

    u.clean_buffer();
    // gestione della scelta con switch
    switch (choice){
        case 1:
            // caso 1 per la modifica della data dell'appuntamento, con validazione della data inserita
            app.date_appointment = r.request_date();
            break;
        case 2:
            // caso 2 per la modifica dell'orario dell'appuntamento, con validazione dell'orario inserito
            app.time = r.request_time();
            break;
        case 3:
            // caso 3 per la modifica della descrizione dell'appuntamento
            cout << "Inserisci la nuova descrizione dell'appuntamento: " << endl;
            getline(cin, app.description);
            app.description = v.check_separator(app.description);
            //u.clean_buffer();
            break;
        case 4:
            // caso 4 per non fare nessuna modifica e tornare indietro
            break;
        default:
            cout << "Scelta non valida, impossibile modificare l'appuntamento" << endl;
    }
    return app;
}


