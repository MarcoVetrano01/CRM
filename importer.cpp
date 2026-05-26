#include <fstream>
#include <vector>
#include <bits/stdc++.h>
#include <filesystem>
#include "data_structure.h"
#include "importer.h"

namespace fs = std::filesystem;
using namespace data_structures;
using namespace std;



void Importer::export_to_txt(vector<client> clients){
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
    for (size_t i = 0; i < clients.size(); i++){
        file_clienti << clients[i].client_id << "|" << clients[i].name << "|" << clients[i].surname << "|" << clients[i].email << "|" << clients[i].mobile << endl;
    }
    file_clienti.close();
    
    // scrivo i campi di interesse per ogni contratto, separando tutto con il carattere "|"
    file_contratti << "ID Contratto | ID Cliente | Data del contratto | Descrizione del contratto | Nome del file del contratto" << endl;
    for (size_t i = 0; i < clients.size(); i++){
        for (size_t j = 0; j < clients[i].contracts.size(); j++){
            file_contratti << clients[i].contracts[j].contract_id << "|" << clients[i].contracts[j].client_id << "|" << clients[i].contracts[j].date_contract << "|" << clients[i].contracts[j].description << "|" << clients[i].contracts[j].document_txt << endl;
        }
    }
    file_contratti.close();
    
    // scrivo i campi che mi interessano per gli appuntamenti allo stesso modo
    file_appuntamenti << "ID Appuntamento | ID Cliente | Data dell'appuntamento | Ora dell'appuntamento | Descrizione dell'appuntamento" << endl;
    for (size_t i = 0; i < clients.size(); i++){
        for (size_t j = 0; j < clients[i].appointments.size(); j++){
            file_appuntamenti << clients[i].appointments[j].appointment_id << "|" << clients[i].appointments[j].client_id << "|" << clients[i].appointments[j].date_appointment << "|" << clients[i].appointments[j].time << "|" << clients[i].appointments[j].description << endl;
        }
    }
    file_appuntamenti.close();
}

vector<client> Importer::import_from_txt(){
    // Funzione per l'importazione dei dati

    vector<client> crm_imported;
    string riga;
    string file_clienti = "./filesCRM/clients.txt", file_contratti = "./filesCRM/contracts.txt", file_appuntamenti = "./filesCRM/appointments.txt";

    // Apro i file in lettura e controllo che siano stati aperti correttamente
    if (fs::exists(file_clienti) && fs::exists(file_contratti) && fs::exists(file_appuntamenti)){
        cout << "Importazione CRM in corso..." << endl;
    }
    else{
        cout << "Uno o più file non sono stati trovati, impossibile importare i dati" << endl;
        return crm_imported;

    }
    ifstream file_1(file_clienti);
    ifstream file_2(file_contratti);
    ifstream file_3(file_appuntamenti);

    if (!file_1.is_open()){
        cout << "Errore nell'apertura del file" << file_clienti << endl;
        return crm_imported;
    }
    if (!file_2.is_open()){
        cout << "Errore nell'apertura del file" << file_contratti << endl;
        return crm_imported;
    }
    if (!file_3.is_open()){
        cout << "Errore nell'apertura del file" << file_appuntamenti << endl;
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

        crm_imported.push_back(new_client);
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

        for (size_t i = 0; i < crm_imported.size(); i++){
            if (crm_imported[i].client_id == client_id){
                crm_imported[i].contracts.push_back(new_contract);
            }
        }
    }
    file_2.close();
    
    // Importazione appuntamenti
    getline(file_3, riga);
    while(getline(file_3, riga)){
        stringstream ss(riga);
        string appointment_id, client_id, date_appointment, time, description;
        getline(ss, appointment_id, '|');
        getline(ss, client_id, '|');
        getline(ss, date_appointment, '|');
        getline(ss, time, '|');
        getline(ss, description, '|');

        struct appointment new_appointment;
        new_appointment.appointment_id = appointment_id;
        new_appointment.client_id = client_id;
        new_appointment.date_appointment = date_appointment;
        new_appointment.time = time;
        new_appointment.description = description;

        for (size_t i = 0; i < crm_imported.size(); i++){
            if (crm_imported[i].client_id == client_id){
                crm_imported[i].appointments.push_back(new_appointment);
            }
        }
    }
    file_3.close();

    cout << "Importazione completata con successo" << endl;
    return crm_imported;
}


