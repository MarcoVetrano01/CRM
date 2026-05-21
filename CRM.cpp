#include <bits/stdc++.h> 
#include <regex>
#include <random>
#include <iostream>
#include <fstream>
#include <vector>
#include <utility>
#include <filesystem>
#include <limits>

// Utilizzo il namespace std::filesystem per la gestione dei file e delle cartelle
namespace fs = std::filesystem;
using namespace std;

// Definisco le strutture dati per clienti, contratti e appuntamenti dentro un namespace dedicato. Definisco qui dentro anche la struttura
// dati per il CRM
namespace data_structures{

    // Nella struttura dati dei contratti inserisco un ID univoco, l'ID del cliente a cui è associato, la data del contratto
    // una descrizione ed il nome del file .txt in cui è salvato il contratto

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

    // Funzione per generare gli ID univoci.
    string generate_id(){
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
};

using namespace data_structures;

class Validator{
    // La classe Validator contiene tutti i metodi per controllare che i dati inseriti dall'utente siano validi
    protected:
        bool is_unique_email(CRM crm, string email){
            // Funzione per controllare che l'email inserita non esista già associata ad un altro cliente
            for (int i = 0; i < crm.clients.size(); i++){
                if (crm.clients[i].email == email){
                    cout << "L'email inserita è già associata al cliente " << crm.clients[i].name << " " << crm.clients[i].surname << endl;
                    return false;
                }
            }
            return true;
        }

        bool is_unique_mobile(CRM crm, string mobile){
            // Funzione per controllare che il numero di telefono inserito non sia già associato ad un altro cliente
            for (int i = 0; i < crm.clients.size(); i++){
                if (crm.clients[i].mobile == mobile){
                    cout << "Il numero di telefono inserito è già associato al cliente " << crm.clients[i].name << " " << crm.clients[i].surname << endl;
                    return false;
                }
            }
            return true;
        }

        bool validate_email(CRM crm, string email){
            // Funzione per controllare che l'email abbia la formattazione corretta
            
            string user, domain, extension, domain_extension;
            // Separo la parte user dalla parte domain e controllo che ci sia almeno una chiocciola e ne salvo l'indice se presente
            int index = email.find('@');
            if (index == string::npos) {
                return false;
            }
            else{
                // se la chiocciola è presente, salvo la parte user e la parte domain_extension 
                // (che contiene sia il dominio che l'estensione)

                user = email.substr(0, index);
                domain_extension = email.substr(index + 1);

                // Separo la parte del dominio dall'estensione e controllo che ci sia almeno un punto, e ne salvo l'indice in caso
                int index_dot = domain_extension.find('.');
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
            if (!is_unique_email(crm, email)){
                return false;
            }
            return true;
        }

        bool validate_mobile(CRM crm, string mobile){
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
            if (!is_unique_mobile(crm, mobile)){
                return false;
            }
            return true;
        }

        bool validate_name(string name){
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
        
        bool validate_surname(string surname){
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
        
        bool check_leap(int year){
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
};

class ImportExport{
    // Classe per l'importazione ed esportazione dei dati, contiene metodi per esportare i dati in file .txt 
    // e importare i dati da file .txt

    protected:

        void export_to_txt(CRM crm){
            // Funzione per esportare i dati del CRM in file .txt, viene creato un file per i clienti, uno per i contratti e 
            // uno per gli appuntamenti.

            fs::create_directory("./filesCRM");
            ofstream file_clienti = ofstream("./filesCRM/clients.txt");
            ofstream file_contratti = ofstream("./filesCRM/contracts.txt");
            ofstream file_appuntamenti = ofstream("./filesCRM/appointments.txt");

            // Controllo che i file siano stati aperti correttamente
            if (!file_clienti.is_open()){
                cout << "Errore nell'apertura del file." << endl;
                return;
            }
            if (!file_contratti.is_open()){
                cout << "Errore nell'apertura del file." << endl;
                return;
            }
            if (!file_appuntamenti.is_open()){
                cout << "Errore nell'apertura del file." << endl;
                return;
            }

            // scrivo i campi di interesse per ogni cliente, separando tutto con il carattere "|"
            file_clienti << "ID Cliente | Nome | Cognome | Email | Numero di telefono" << endl;
            for (int i = 0; i < crm.clients.size(); i++){
                file_clienti << crm.clients[i].client_id << "|" << crm.clients[i].name << "|" << crm.clients[i].surname << "|" << crm.clients[i].email << "|" << crm.clients[i].mobile << endl;
            }
            file_clienti.close();
            
            // scrivo i campi di interesse per ogni contratto, separando tutto con il carattere "|"
            file_contratti << "ID Contratto | ID Cliente | Data del contratto | Descrizione del contratto | Nome del file del contratto" << endl;
            for (int i = 0; i < crm.clients.size(); i++){
                for (int j = 0; j < crm.clients[i].contracts.size(); j++){
                    file_contratti << crm.clients[i].contracts[j].contract_id << "|" << crm.clients[i].contracts[j].client_id << "|" << crm.clients[i].contracts[j].date_contract << "|" << crm.clients[i].contracts[j].description << "|" << crm.clients[i].contracts[j].document_txt << endl;
                }
            }
            file_contratti.close();
            
            // scrivo i campi che mi interessano per gli appuntamenti allo stesso modo
            file_appuntamenti << "ID Appuntamento | ID Cliente | Data dell'appuntamento | Descrizione dell'appuntamento" << endl;
            for (int i = 0; i < crm.clients.size(); i++){
                for (int j = 0; j < crm.clients[i].appointments.size(); j++){
                    file_appuntamenti << crm.clients[i].appointments[j].appointment_id << "|" << crm.clients[i].appointments[j].client_id << "|" << crm.clients[i].appointments[j].date_appointment << "|" << crm.clients[i].appointments[j].description << endl;
                }
            }
            file_appuntamenti.close();
        }
        
        CRM import_from_txt(string file_clienti, string file_contratti, string file_appuntamenti){
            // Funzione per l'importazione dei dati

            CRM crm_imported;
            string riga;

            // Apro i file in lettura e controllo che siano stati aperti correttamente
            ifstream file_1(file_clienti);
            ifstream file_2(file_contratti);
            ifstream file_3(file_appuntamenti);

            if (!file_1.is_open()){
                cout << "Errore nell'apertura del file." << endl;
                return crm_imported;
            }
            if (!file_2.is_open()){
                cout << "Errore nell'apertura del file." << endl;
                return crm_imported;
            }
            if (!file_3.is_open()){
                cout << "Errore nell'apertura del file." << endl;
                return crm_imported;
            }

            // Salto la prima riga
            getline(file_1, riga);
            
            while (getline(file_1, riga)){
                // Inizio a leggere e a salvare nelle rispettive variabili i campi di interesse per i clienti, fermando la lettura al 
                // carattere "|"
                stringstream ss(riga);
                string client_id, name, surname, email, mobile;
                getline(ss, client_id, '|');
                getline(ss, name, '|');
                getline(ss, surname, '|');
                getline(ss, email, '|');
                getline(ss, mobile, '|');

                // Salvo tutti i dati in una struttura dati client che inserisco nel CRM
                struct client new_client;
                new_client.client_id = client_id;
                new_client.name = name;
                new_client.surname = surname;
                new_client.email = email;
                new_client.mobile = mobile;

                crm_imported.clients.push_back(new_client);
            }
            file_1.close();
            
            // Mi muovo allo stesso modo con contratti e appuntamenti, creando oggetti contract e appointment e inserendoli nei rispettivi clienti, 
            // identificati tramite l'ID cliente associato ad ogni contratto e appuntamento
            getline(file_2, riga);
            while(getline(file_2, riga)){
                stringstream ss(riga);
                string contract_id, client_id, date_contract, description, document_txt;
                getline(ss, contract_id, '|');
                getline(ss, client_id, '|');
                getline(ss, date_contract, '|');
                getline(ss, description, '|');
                getline(ss, document_txt, '|');

                struct contract new_contract;
                new_contract.contract_id = contract_id;
                new_contract.client_id = client_id;
                new_contract.date_contract = date_contract;
                new_contract.description = description;
                new_contract.document_txt = document_txt;

                for (int i = 0; i < crm_imported.clients.size(); i++){
                    if (crm_imported.clients[i].client_id == client_id){
                        crm_imported.clients[i].contracts.push_back(new_contract);
                    }
                }
            }
            file_2.close();
            
            // Importazione appuntamenti
            getline(file_3, riga);
            while(getline(file_3, riga)){
                stringstream ss(riga);
                string appointment_id, client_id, date_appointment, description;
                getline(ss, appointment_id, '|');
                getline(ss, client_id, '|');
                getline(ss, date_appointment, '|');
                getline(ss, description, '|');

                struct appointment new_appointment;
                new_appointment.appointment_id = appointment_id;
                new_appointment.client_id = client_id;
                new_appointment.date_appointment = date_appointment;
                new_appointment.description = description;

                for (int i = 0; i < crm_imported.clients.size(); i++){
                    if (crm_imported.clients[i].client_id == client_id){
                        crm_imported.clients[i].appointments.push_back(new_appointment);
                    }
                }
            }
            file_3.close();

            cout << "Importazione completata con successo" << endl;
            return crm_imported;
    }
};

class Request: public Validator{
    // Classe per la gestione delle richieste all'utente da tastiera, contiene i metodi per richiedere i dati necessari per 
    // creare clienti, contratti e appuntamenti. Eredita tutti i metodi di Validator e ImportExport
    protected:

        void create_folder(string folder_name){
            // Funzione per creare una cartella con il nome dell'ID del cliente, all'interno della cartella contracts, 
            // in cui salvare i contratti associati al cliente
            error_code ec;
            cout << folder_name << endl;
            
            // Controllo se la cartella esiste già, in caso contrario la creo, e in caso di errore stampo un messaggio di errore
            if (fs::create_directories("./filesCRM/contracts/" + folder_name, ec)){
                cout << "Cartella creata con successo" << endl;
            }
            else{
                cout << "Errore nella creazione della cartella: " << ec.message() << endl;
            }
        }

        string request_name(){
            // Funzione per la richiesta del nome, richiede il nome da tastiera e ne valida la formattazione
            string name;
            cout << "Inserisci il nome del cliente: " << endl;
            cin >> name;
            // Pulisco il buffer dopo ogni input per evitare problemi
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            // Se il nome non è corretto continua a richiederlo in loop
            while (!validate_name(name)){
                cout << "Il nome inserito non è valido, inserisci un nome composto solo da lettere: " << endl;
                cin >> name;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            return name;
        }
        string request_surname(){
            // Funzione per la richiesta del cognome, richiede il cognome da tastiera e ne valida la formattazione
            string surname;
            cout << "Inserisci il cognome del cliente: " << endl;
            cin >> surname;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            // Se il cognome non è corretto continua a richiederlo in loop
            while (!validate_surname(surname)){
                cout << "Il cognome inserito non è valido, inserisci un cognome composto solo da lettere: " << endl;
                cin >> surname;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            return surname;
        }

        string request_email(CRM crm){
            // Funzione per le richieste di email da tastiera con controlli della formattazione e dell'unicità dell'email all'interno 
            // del CRM
            string email;
            cout << "Inserisci l'email del cliente: " << endl;
            cin >> email;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            while (!validate_email(crm, email)){
                cout << "L'email inserita non è valida, inserisci un'email valida: " << endl;
                cin >> email;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            return email;
        }

        string request_mobile(CRM crm){
            // Funzione per gestire le richieste dei numeri di cellulare con controlli di formattazione e unicità all'interno del CRM
            string mobile;
            cout << "Inserisci il numero di telefono del cliente: " << endl;
            cin >> mobile;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            while (!validate_mobile(crm, mobile)){
                cout << "Il numero di telefono inserito non è valido, inserisci un numero di telefono composto da 10 cifre: " << endl;
                cin >> mobile;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            return mobile;
        }

        string request_date(){
            // Funzione la gestione delle richieste delle date per appuntamenti e contratti. Controlla che la data inserita sia valida
            // assicurandosi che la data esista realmente
            int gg, mm, aaaa;

            // Richiesta anno
            cout << "Inserisci l'anno dell'evento (aaaa): " << endl;
            cin >> aaaa;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // Richiesta mese
            cout << "Inserisci il mese dell'evento (mm): " << endl;
            cin >> mm;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // Controllo che il mese sia compreso tra 1 e 12, se non lo è continua a richiederlo in loop
            while (mm < 1 || mm > 12){
                cout << "Il mese inserito non è valido, inserisci un mese compreso tra 1 e 12: " << endl;
                cin >> mm;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            // Controllo che l'anno non sia bisestile
            bool is_leap = check_leap(aaaa);
            cout << "Inserisci il giorno dell'evento (gg): " << endl;
            // Richiesta giorno
            cin >> gg;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // Controllo che il giorno sia valido in base al mese inserito
            if (mm == 1 || mm == 3 || mm == 5 || mm == 7 || mm == 8 || mm == 10 || mm == 12){
                while (gg < 1 || gg > 31){
                    cout << "Il giorno inserito non è valido, inserisci un giorno compreso tra 1 e 31: " << endl;
                    cin >> gg;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
            else if (mm == 4 || mm == 6 || mm == 9 || mm == 11){
                while (gg < 1 || gg > 30){
                    cout << "Il giorno inserito non è valido, inserisci un giorno compreso tra 1 e 30: " << endl;
                    cin >> gg;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
            else if (mm == 2){
                if (is_leap){
                    while (gg < 1 || gg > 29){
                    cout << "Il giorno inserito non è valido, inserisci un giorno compreso tra 1 e 29: " << endl;
                    cin >> gg;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }
                }
                else{
                    while (gg < 1 || gg > 28){
                        cout << "Il giorno inserito non è valido, inserisci un giorno compreso tra 1 e 28: " << endl;
                        cin >> gg;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }
                }
            }

            // Trasformo tutto in stringa e aggiungo zeri per mantenere la formattazione gg/mm/aaaa per la leggibilità
            string gg_string = to_string(gg);
            string mm_string = to_string(mm);
            string aaaa_string = to_string(aaaa);
            if (gg_string.length() == 1){
                gg_string = "0" + gg_string;
            }
            if (mm_string.length() == 1){
                mm_string = "0" + mm_string;
            }
            if (aaaa_string.length() != 4){
                aaaa_string = string(4 - aaaa_string.length(), '0') + aaaa_string;
            }
            string date_appointment = gg_string + "/" + mm_string + "/" + aaaa_string;
            return date_appointment;
        }

        string request_time(){
            // Funzione per la gestione delle richieste degli orari degli appuntamenti
            string time; 
            int hh, mm;

            cout << "Inserisci l'orario dell'appuntamento (hh): " << endl;

            // Controllo che l'ora sia valida e compresa tra 00 e 23, se non lo è continua a richiederla in loop
            cin >> hh;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            while (hh < 0 || hh > 23){
                cout << "L'orario inserito non è valido, inserisci un orario compreso tra 00 e 23: " << endl;
                cin >> hh;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            // Faccio lo stesso con i minuti
            cout << "Inserisci i minuti dell'appuntamento (mm): " << endl;
            cin >> mm;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            while (mm < 0 || mm > 59){
                cout << "I minuti inseriti non sono validi, inserisci minuti compresi tra 00 e 59: " << endl;
                cin >> mm;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            
            // Trasformo tutto in stringa e aggiungo zeri per mantenere la formattazione hh:mm per la leggibilità
            string hh_string = to_string(hh);
            string mm_string = to_string(mm);
            if (hh_string.length() == 1){
                hh_string = "0" + hh_string;
            }
            if (mm_string.length() == 1){
                mm_string = "0" + mm_string;
            }
            time = hh_string + ":" + mm_string;

            return time;
        }

        contract request_contract(string client_id){
            // Funzione per la gestione delle richieste dei dati per i contratti

            string contratto, contract_id, date_contract, description, document_txt, folder_name;

            // genero un id per il contratto e richiedo la data della stipula
            contract_id = generate_id();
            date_contract = request_date();
            cout << "Inserisci la descrizione del contratto: " << endl;
            getline(cin, description);
        
            // Inserisco il nome del file per il contratto
            cout << "Inserisci il nome del file per il contratto: " << endl;
            cin >> document_txt;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (document_txt.find(".txt") == string::npos){
                document_txt += ".txt";
            }
            folder_name = client_id;

            // Creo la cartella legata all'ID del cliente e dove salverò i suoi contratti
            create_folder(folder_name);
            // Apro il file del contratto e ne controllo l'apertura
            ofstream file("./filesCRM/contracts/" + folder_name + "/" + document_txt);
            if (!file.is_open()) {
                cout << "Errore nell'apertura del file." << endl;
                return contract{};
            }
            // Richiedo all'utente cosa vuole scrivere sul contratto
            cout << "Inserisci il contenuto del contratto: " << endl;

            getline(cin, contratto);
            file << contratto << endl;
            file.close();
            cout << "Contratto salvato con successo" << endl;
            return contract{contract_id, client_id, date_contract, document_txt, description};
        }

        appointment request_appointment(string client_id){
            // Funzione per la gestione delle richieste per gli appuntamenti
            string appointment_id, date_appointment, time, description;
            date_appointment = request_date();
            time = request_time();
            appointment_id = generate_id();
            
            cout << "Inserisci una descrizione perl'appuntamento: " << endl;
            getline(cin, description);
            return appointment{appointment_id, client_id, date_appointment, time, description};
        }
        
        CRM add_client(CRM crm){
            // Funzione per l'aggiunta di un nuovo cliente al CRM
            struct client new_client;
            new_client.client_id = generate_id();
            new_client.name = request_name();
            new_client.surname = request_surname();
            new_client.email = request_email(crm);
            new_client.mobile = request_mobile(crm);
            crm.clients.push_back(new_client);
            return crm;
        }

        client add_contract(client c){
            // Funzione per l'aggiunta di un nuovo contratto ad un cliente
            cout << c.client_id << endl;
            contract new_contract = request_contract(c.client_id);
            c.contracts.push_back(new_contract);
            return c;
        }

        client add_appointment(client c){
            // Funzione per l'aggiunta di un nuovo appuntamento per un cliente
            appointment new_appointment = request_appointment(c.client_id);
            c.appointments.push_back(new_appointment);
            return c;
        }       
};

class Remover{
    // Classe per la rimozione di clienti, contratti ed appuntamenti
    protected:
        CRM remove_client(CRM crm, int index){
            // Funzione per la rimozione di un cliente dal CRM. Quando un cliente viene rimosso vengono rimossi anche tutti i contratti
            // ad esso associati e le cartelle in cui sono salvati i contratti
            if (index < crm.clients.size()){
                // Eliminazione della cartella del cliente
                if (crm.clients[index].contracts.size() > 0){
                    fs::remove_all("./filesCRM/contracts/" + crm.clients[index].client_id);
                }
                // Eliminazione del cliente dal CRM. Faccio lo swap con l'ultimo cliente del vettore per evitare di lasciare buchi o dover
                // spostare tutto
                swap(crm.clients[index], crm.clients[crm.clients.size() - 1]);
                crm.clients.pop_back();
            }
            else{
                cout << "Indice non valido, impossibile rimuovere il cliente" << endl;
            }
            return crm;
        }

        client remove_contract(client c, int index){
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

        client remove_appointment(client c, int index){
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
};

class Modifier: public Request, public Remover{
    // Classe per la modifica dei dati dei clienti. Contiene metodi per visualizzare i clienti, contratti e appuntamenti
    // e per modificare i dati dei clienti, contratti e appuntamenti. Eredita i metodi di Request e Remover
    protected:
        void pulisci_schermo() {
            // Funzione per pulire il terminale, viene chiamata per non lasciare confusione e rendere più leggibile tutto
                std::cout << "\033[2J";
            }
        void show_clients(CRM crm){
            // Funzione per mostrare la lista dei clienti salvati nel CRM
            pulisci_schermo();
            cout << "\nLista dei clienti: " << endl;
            for (int i = 0; i < crm.clients.size(); i++){
                cout << i << ". " << crm.clients[i].name << " " << crm.clients[i].surname << endl;
            }
            cout << crm.clients.size() << ". Indietro" << endl;
        }
        
        void show_contracts(client c){
            // Funzione per mostrare la lista dei contratti associati ad un cliente
            pulisci_schermo();
            cout << "\nLista dei contratti: " << endl;
            for (int i = 0; i < c.contracts.size(); i++){
                cout << i << ". " << c.contracts[i].contract_id << " - " << c.contracts[i].date_contract << endl;
                cout << "Descrizione: " << c.contracts[i].description << endl;
            }
            cout << c.contracts.size() << ". Indietro" << endl;
        }

        void show_appointments(client c){
            // Funzione per mostrare la Lista degli appuntamenti associati ad un cliente
            pulisci_schermo();
            cout << "\nLista degli appuntamenti: " << endl;
            for (int i = 0; i < c.appointments.size(); i++){
                cout << i << ". " << c.appointments[i].appointment_id << " - " << c.appointments[i].date_appointment << " " << c.appointments[i].time << endl;
                cout << "Descrizione: " << c.appointments[i].description << endl;
            }
            cout << c.appointments.size() << ". Indietro" << endl;
        }

        CRM modify_client(CRM crm, int index){
            // Funzione per la modifica dei dati di un cliente. 
            
            // Mostro la lista dei dati del cliente e chiedo all'utente cosa vuole modificare o se vuole aggiundere nuovi contratti
            // o appuntamenti
            cout << "Dettagli Cliente: \n" << endl;
            cout << "Nome: " << crm.clients[index].name << endl;
            cout << "Cognome: " << crm.clients[index].surname << endl;
            cout << "Email: " << crm.clients[index].email << endl;
            cout << "Numero di telefono: " << crm.clients[index].mobile << endl;
            cout << "Contratti: " << crm.clients[index].contracts.size() << endl;
            cout << "Appuntamenti: " << crm.clients[index].appointments.size() << endl;
            cout << "Cosa vuoi modificare del cliente? Inserisci il numero corrispondente: " << endl;
            cout << "1. Nome" << endl;
            cout << "2. Cognome" << endl;
            cout << "3. Email" << endl;
            cout << "4. Numero di telefono" << endl;
            cout << "5. Contratti" << endl;
            cout << "6. Appuntamenti" << endl;
            cout << "7. Aggiungi contratto" << endl;
            cout << "8. Aggiungi appuntamento" << endl;
            cout << "9. Nessuna modifica" << endl;
            int choice, index_contract, index_appointment;
            cin >> choice;
            // gestione di input non validi per la scelta da modificare
            while (cin.fail()){
                cout << "Input non valido, inserisci un numero corrispondente alla scelta: " << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin >> choice;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // gestione della scelta con switch
            switch (choice){
                
                case 1:
                    // se viene scelto 1 viene chiamata la funzione per la modifica del nome (che valida anche la formattazione)
                    crm.clients[index].name = request_name();
                    break;
                case 2:
                    // caso 2 per la modifica del cognome, con validazione della formattazione
                    crm.clients[index].surname = request_surname();
                    break;
                case 3:
                    // caso 3 per la modifica dell'email, con validazione della formattazione e dell'unicità all'interno del CRM
                    crm.clients[index].email = request_email(crm);
                    break;
                case 4:
                    // caso 4 per la modifica del numero di telefono, con validazione della formattazione e dell'unicità all'interno del CRM
                    crm.clients[index].mobile = request_mobile(crm);
                    break;
                case 5:
                    // caso 5 per la modifica dei contratti associati al cliente. Se il cliente non ha contratti associati viene
                    // stampato un messaggio e si torna indietro, altrimenti viene mostrata la lista dei contratti da modificare
                    if (crm.clients[index].contracts.size() == 0){
                        cout << "Non ci sono contratti da modificare per questo cliente" << endl;
                        break;
                    }
                    
                    cout << "Quale contratto vuoi modificare? Inserisci l'indice corrispondente: " << endl;
                    show_contracts(crm.clients[index]);
                    cin >> index_contract;
                    
                    while(cin.fail() || index_contract < 0 || index_contract > crm.clients[index].contracts.size()){
                        cout << "Input non valido, inserisci un numero intero contenuto nella lista." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cin >> index_contract;
                    }
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    // se viene scelto l'indice corrispondente a "Indietro" non viene fatta nessuna modifica
                    if (index_contract == crm.clients[index].contracts.size()){
                        pulisci_schermo();
                        break;
                    }
                    // se viene scelto un altro indice (valido), viene chiamata la funzione per la modifica di quel contratto selezionato
                    else{
                        crm.clients[index] = modify_contract(crm.clients[index], index_contract);
                        pulisci_schermo();
                        break;
                    }
                case 6:
                    // caso 6 per la modifica degli appuntamenti associati al cliente, con la stessa logica del caso 5 per i contratti
                    if (crm.clients[index].appointments.size() == 0){
                        cout << "Non ci sono appuntamenti da modificare per questo cliente" << endl;
                        break;
                    }
                    show_appointments(crm.clients[index]);
                    cout << "Quale appuntamento vuoi modificare? Inserisci l'indice corrispondente: " << endl;
                    cin >> index_appointment;
                    while (cin.fail()){
                        cout << "Input non valido, inserisci un numero corrispondente alla scelta: " << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cin >> index_appointment;
                    }
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    if (index_appointment == crm.clients[index].appointments.size()){
                        pulisci_schermo();
                        break;
                    }
                    else{
                        crm.clients[index] = modify_appointment(crm.clients[index], index_appointment);
                        pulisci_schermo();
                        break;
                    }
                case 7:
                    // caso 7 pe l'aggiunta di un nuovo contratto al cliente
                    crm.clients[index] = add_contract(crm.clients[index]);
                    break;
                case 8:
                    // caso 8 per l'aggiunta di un nuovo appuntamento al cliente
                    crm.clients[index] = add_appointment(crm.clients[index]);
                    break;
                case 9:
                    // caso 9 per non fare nessuna modifica e tornare indietro
                    break;
                default:
                    // in ogni altro caso si stampa un messaggio di errore e non viene fatta nessuna modifica
                    cout << "Scelta non valida, impossibile modificare il cliente" << endl;
            }
            return crm;
        }

        client modify_appointment(client c, int appointment_index){
            // Funzione per la modifica di un appuntamento

            // Chiedo all'utente cosa voglia modificare dell'appuntamento e gestisco la scelta con switch
            cout << "Cosa vuoi modificare dell'appuntamento? Inserisci il numero corrispondente: " << endl;
            cout << "1. Data" << endl;
            cout << "2. Orario" << endl;
            cout << "3. Descrizione" << endl;
            cout << "4. Elimina" << endl;
            cout << "5. Nessuna modifica" << endl;
            int choice;
            cin >> choice;
            // Controllo sempre che l'input sia valido e gestisco gli errori mantenendo l'utente in loop
            while (cin.fail()){
                cout << "Input non valido, inserisci un numero corrispondente alla scelta: " << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin >> choice;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            // gestione della scelta con switch
            switch (choice){
                case 1:
                    // caso 1 per la modifica della data dell'appuntamento, con validazione della data inserita
                    c.appointments[appointment_index].date_appointment = request_date();
                    break;
                case 2:
                    // caso 2 per la modifica dell'orario dell'appuntamento, con validazione dell'orario inserito
                    c.appointments[appointment_index].time = request_time();
                    break;
                case 3:
                    // caso 3 per la modifica della descrizione dell'appuntamento
                    cout << "Inserisci la nuova descrizione dell'appuntamento: " << endl;
                    cin >> c.appointments[appointment_index].description;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                case 4:
                    // caso 4 per rimuovere l'appuntamento
                    c = remove_appointment(c, appointment_index);
                    cout << "Appuntamento eliminato con successo" << endl;
                    break;
                case 5:
                    // caso 5 per non fare nessuna modifica e tornare indietro
                    break;
                default:
                    cout << "Scelta non valida, impossibile modificare l'appuntamento" << endl;
            }
            return c;
        }

        client modify_contract(client c, int contract_index){
            // Funzione per la modifica di un contratto associato ad un cliente

            // Apro il file del contratto in modalità lettura e ne mostro il contenuto al cliente
            ifstream file = ifstream("./filesCRM/contracts/" + c.client_id + "/" + c.contracts[contract_index].document_txt);
            string riga;
            int choice;
            ofstream file_app;
            ofstream file_over;
            string testo;
            string testo_over;

            if (!file.is_open()){
                cout << "Errore nell'apertura del file." << endl;
                return c;
            }
            cout << "Contenuto del contratto " << c.contracts[contract_index].document_txt << ":" << endl;
            cout << "Data: " << c.contracts[contract_index].date_contract << endl;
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
            cout << "3. Elimina" << endl;
            cout << "4. Nessuna modifica" << endl;
            
            cin >> choice;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            switch (choice){
                case 1:
                    // se scegli di modificare il file viene aperto in modalità append e viene chiesto all'utente di inserire il testo da aggiungere al contratto
                    file_app = ofstream("./filesCRM/contracts/" + c.client_id + "/" + c.contracts[contract_index].document_txt, ios::app);
                    if (!file_app.is_open()){
                        cout << "Errore nell'apertura del file." << endl;
                        return c;
                    }
                    cout << "Inserisci il testo da aggiungere al contratto: " << endl;
                    getline(cin, testo);
                    file_app << testo << endl;
                    file_app.close();
                    break;
                case 2:
                    // se viene scelto di sovrascrivere il file viene aperto in modalità out e viene chiesto all'utente di inserire il nuovo testo del contratto
                    file_over = ofstream("./filesCRM/contracts/" + c.client_id + "/" +c.contracts[contract_index].document_txt);
                    if (!file_over.is_open()){
                        cout << "Errore nell'apertura del file." << endl;
                        return c;
                    }
                    cout << "Inserisci il nuovo testo del contratto: " << endl;
                    getline(cin, testo_over);
                    file_over << testo_over << endl;
                    file_over.close();
                    break;
                case 3:
                    // nel caso 3 viene chiamata la funzione per l'eliminazione del contratto, che elimina anche il file associato ad esso
                    c = remove_contract(c, contract_index);
                    cout << "Contratto eliminato con successo" << endl;
                    break;
                case 4:
                    // caso 4 per non fare nessuna modifica e tornare indietro
                    break;
                default:
                    cout << "Scelta non valida, impossibile modificare il contratto" << endl;

            }
            return c;
        }

};



class Searcher{
    // classe per le funzioni di ricerca dei clienti all'interno del CRM, con ricerche per nome o cognome. Utilizza le regex per permettere ricerche anche parziali e case-insensitive
    protected:
        CRM search_by_name(CRM crm, string name){
            // Funzione per la ricerca dei clienti per nome
            bool found = false;
            int index;
            CRM searched_clients;
            // definisco un pattern regex che cerca per nome e permette ricerche parziali e non sensibili a lettere maiuscole o minuscole
            regex pattern(name + ".*", regex_constants::icase);
            for (int i = 0; i < crm.clients.size(); i++){
                
                // controllo se ogni utente della lista corrisponde al pattern e se si lo aggiungo a un CRM temporaneo, 
                // dove salvo anche l'indice del cliente nel CRM originale per poterlo modificare o eliminare in seguito se necessario 
                // senza doverlo ricercare
                if (regex_search(crm.clients[i].name, pattern)){
                    found = true;
                    searched_clients.index_client.push_back(i);
                    searched_clients.clients.push_back(crm.clients[i]);
                }
            }
            // se nessun cliente corrisponde alla ricerca viene stampato un messaggio di errore
            if (!found){
                cout << "Nessun cliente trovato con il nome inserito" << endl;
            }
            return searched_clients;
        }

        CRM search_by_surname(CRM crm, string surname){
            // Funzione con la stessa logica di search_by_name ma per la ricerca dei clienti per cognome
            bool found = false;
            int index;
            CRM searched_clients;
            regex pattern(surname + ".*", regex_constants::icase);
            for (int i = 0; i < crm.clients.size(); i++){
                            
                if (regex_search(crm.clients[i].surname, pattern)){
                    found = true;
                    searched_clients.index_client.push_back(i);
                    searched_clients.clients.push_back(crm.clients[i]);
                }
            }
            if (!found){
                cout << "Nessun cliente trovato con il cognome inserito" << endl;
            }
            return searched_clients;
        }
};

class ClientManager: public Modifier, public Searcher, public ImportExport{
    // Classe principale che gestisce il CRM, contiene il menu principale e utilizza i metodi ereditati da Modifier, Searcher e ImportExport per gestire tutte le funzionalità del CRM
    public:
        CRM crm_system;

        ClientManager(){
            // Costruttore della classe che importa in automatico i dati salvati nei file di testo alla creazione dell'oggetto (se presenti)
            string file_clients = "./filesCRM/clients.txt";
            string file_contracts = "./filesCRM/contracts.txt";
            string file_appointments = "./filesCRM/appointments.txt";
            crm_system = import_from_txt(file_clients, file_contracts, file_appointments);
        }

        void menu(){
            int choice, operation_choice, index_search, index_client_remove, search_choice, index;
            CRM crm_found;
            string name, surname;
            
            // Apro il menù principale con un while true che continua all'infinito
            while (true){
                bool is_back = false;

                // Stampo il menù principale con le scelte e chiedo all'utente cosa vuole fare
                cout << "Benvenuto nel CRM per le assicurazioni, cosa vuoi fare? Inserisci il numero corrispondente: " << endl;
                cout << "1. Aggiungi cliente" << endl;
                cout << "2. Mostra e modifica clienti" << endl;
                cout << "3. Rimuovi cliente" << endl;
                cout << "4. Cerca cliente" << endl;
                cout << "5. Esci" << endl;
                cin >> choice;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                switch (choice){

                    case 1:
                        // caso 1 per l'aggiunta di un nuovo cliente, utilizza il metodo ereditato da Modifier. Dopo l'aggiunta si torna in automatico
                        // al menu principale
                        pulisci_schermo();
                        crm_system = add_client(crm_system);
                        break;

                    case 2:
                        // caso 2 per la visualizzazione e modifica dei clienti. Se nel CRM non sono presenti clienti viene stampato
                        // un messaggio di errore e torna indietro al menu principale
                        if (crm_system.clients.size() == 0){
                            cout << "Non ci sono clienti da mostrare o modificare" << endl;
                            break;
                        }
                        pulisci_schermo();
                        // Mostro la lista dei clienti
                        cout << "Quale cliente vuoi modificare? Inserisci l'indice corrispondente: " << endl;
                        show_clients(crm_system);
                        cin >> index_search;
                        
                        // Controllo che l'input sia valido e che l'indice inserito sia compreso nella lista dei clienti, altrimenti continuo a richiederlo in loop
                        while(cin.fail() || index_search < 0 || index_search > crm_system.clients.size()){
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Input non valido, inserisci un numero intero contenuto nella lista." << endl;
                            cin >> index_search;
                            
                        }
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        // se ho scelto l'indice corrispondente a "Indietro" non viene fatta nessuna modifica, altrimenti viene chiamata la funzione per la modifica del cliente selezionato
                        if (index_search == crm_system.clients.size()){
                            pulisci_schermo();
                            break;
                        }
                        // La funzione modify client se chiamata permette di modificare i dati del cliente selezionato o di aggiungere ad
                        // esso eventi (contratti o appuntamenti)
                        else{
                            crm_system = modify_client(crm_system, index_search);
                            pulisci_schermo();
                            break;
                        }                   
                    case 3:
                        // case 3 per la rimozione dei clienti. Anche qui se non sono presenti clienti viene stampato un messaggio di errore
                        // e si torna indietro al menu principale
                        pulisci_schermo();
                        if (crm_system.clients.size() == 0){
                            cout << "Non ci sono clienti da rimuovere" << endl;
                            break;
                        }
                        
                        cout << "Quale cliente vuoi rimuovere? Inserisci l'indice corrispondente: " << endl;
                        show_clients(crm_system);
                        cin >> index_client_remove;
                        // controllo che l'input sia valido
                        while(cin.fail() || index_client_remove < 0 || index_client_remove > crm_system.clients.size()){
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Input non valido, inserisci un numero intero contenuto nella lista." << endl;
                            cin >> index_client_remove;
                        }
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        // se si seleziona indietro torno al menu principale
                        if (index_client_remove == crm_system.clients.size()){
                            pulisci_schermo();
                            break;
                        }
                        // se invece si seleziona altro rimuovo il cliente selezionato con tutti i file ad esso associati, utilizzando la funzione
                        // ereditata da Remover
                        else{
                            crm_system = remove_client(crm_system, index_client_remove);
                            pulisci_schermo();
                            break;
                        }
                    case 4:
                        // caso 4 per cercare i clienti. anche qui se il CRM è vuoto viene stampato un messaggio di errore e si torna indietro.
                        pulisci_schermo();
                        if (crm_system.clients.size() == 0){
                            cout << "Non ci sono clienti da cercare" << endl;
                            break;
                        }
                        // Richiedo se si voglia cercare per nome o cognome o se si voglia tornare indietro al menu principale
                        cout << "Vuoi cercare un cliente per nome o per cognome? Inserisci il numero corrispondente: " << endl;
                        cout << "1. Nome" << endl;
                        cout << "2. Cognome" << endl;
                        cout << "3. Indietro" << endl;
                        
                        cin >> search_choice;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        switch (search_choice){
                            case 1:
                                // Attivo il metodo per la ricerca per nome che restituisce un CRM temporaneo con i clienti trovati e i loro indici nel
                                // CRM di partenza
                                cout << "Inserisci il nome del cliente da cercare: " << endl;
                                cin >> name;
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                crm_found = search_by_name(crm_system, name);
                                break;
                            case 2:
                                // case 2 fa la stessa cosa del primo ma cercando per cognome
                                cout << "Inserisci il cognome del cliente da cercare: " << endl;
                                cin >> surname;
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                crm_found = search_by_surname(crm_system, surname);
                                break;
                            case 3:
                                // case 3 per tornare indietro al menu principale. Qui si setta una variabile is_back per uscire per uscire dallo switch
                                // con un break, sennò tutte le operazioni successive alla ricerca verrebbero eseguite (compresa l'uscita dal programma)
                                is_back = true;
                                pulisci_schermo();
                                break;
                            default:
                                cout << "Scelta non valida, impossibile eseguire la ricerca" << endl;
                        }
                        if (is_back){
                            break;
                        }
                        show_clients(crm_found);
                        // chiedo se si voglia modificare o rimuovere uno dei clienti trovati o se si voglia tornare al menu principale
                        cout << "\nVuoi fare qualche operazione sui clienti trovati? Inserisci il numero corrispondente: " << endl;
                        cout << "1. Modifica cliente" << endl;
                        cout << "2. Rimuovi cliente" << endl;
                        cout << "3. Nessuna operazione, torna al menu principale" << endl;
                        cin >> operation_choice;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        switch (operation_choice){
                            case 1:
                                // nel primo caso richiedo quale dei clienti si voglia modificare
                                cout << "Quale cliente vuoi modificare? Inserisci l'indice corrispondente: " << endl;
                                show_clients(crm_found);
                                cin >> index_search;
                                while(cin.fail() || index_search < 0 || index_search > crm_found.clients.size()){
                                    cin.clear();
                                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                    cout << "Input non valido, inserisci un numero intero contenuto nella lista." << endl;
                                    cin >> index_search;
                                }
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                // come al solito se si seleziona indietro non viene effettuata nessuna modifica e anche qui setto la variabile is_back a true
                                // per uscire da tutti gli switch
                                if(index_search == crm_found.clients.size()){
                                    is_back = true;
                                    pulisci_schermo();
                                    break;
                                }
                                else{
                                    // sennò individuo il cliente da modificare nel crm originale tramite l'indice salvato nel crm temporaneo
                                    // e lo vado a modificare utilizzando il solito metodo modify_client
                                    index = crm_found.index_client[index_search];
                                    crm_system = modify_client(crm_system, index);
                                    is_back = true;
                                    pulisci_schermo();
                                    break;
                                }
                            case 2:
                                // il caso 2 viene utilizzato per rimuovere uno dei clienti trovati, la logica è la stessa del caso 1
                                show_clients(crm_found);
                                cout << "Quale cliente vuoi rimuovere? Inserisci l'indice corrispondente: " << endl;
                                cin >> index_client_remove;
                                while(cin.fail() || index_client_remove < 0 || index_client_remove > crm_found.clients.size()){
                                    cin.clear();
                                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                    cout << "Input non valido, inserisci un numero intero contenuto nella lista." << endl;
                                    cin >> index_client_remove;
                                }
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                if (index_client_remove == crm_found.clients.size()){
                                    is_back = true;
                                    pulisci_schermo();
                                    break;
                                }
                                else{
                                    index = crm_found.index_client[index_client_remove];
                                    crm_system = remove_client(crm_system, index);
                                    pulisci_schermo();
                                    is_back = true;
                                    break;
                                }
                            case 3:
                                // caso 3 per non fare nessuna operazione sui clienti trovati e tornare al menu principale, anche qui setto is_back a true per uscire da tutti gli switch
                                is_back = true;
                                pulisci_schermo();
                                break;
                            default:
                                cout << "Scelta non valida, impossibile eseguire l'operazione" << endl;
                        }
                    if (is_back){
                        break;
                    }
                    case 5:
                        // caso 5 per uscire dal programma. Prima di uscire viene chiamata la funzione per esportare i dati del CRM nei file 
                        // di testo corrispondenti.
                        export_to_txt(crm_system);
                        cout << "Uscita dal programma, dati salvati con successo" << endl;
                        return;
                    default:
                        cout << "Scelta non valida, impossibile eseguire l'operazione" << endl;
                }
                                  
            }
        } 
};

int main(){
    ClientManager manager;
    manager.menu();
    return 0;
}
