#pragma once
#include <vector>
#include "request.h"
#include "validator.h"
#include "utils.h"


namespace fs = std::filesystem;
namespace ds = data_structures;

class ClientManager{

    private:
        Request r;
        Validator v;
        Utils u;
        string generate_id();
        void create_folder(string folder_name);

    public:
        void get_clients(vector<ds::client> crm);
        void get_contracts(ds::client c);
        void get_appointments(ds::client c);
        ds::contract add_contract(string client_id);
        ds::appointment add_appointment();
        ds::client add_client(vector<ds::client> crm);
        vector<ds::client> remove_client(vector<ds::client> crm, size_t index);
        ds::client remove_contract(ds::client c, size_t index);
        ds::client remove_appointment(ds::client c, size_t index);
        ds::client modify_client(ds::client c, vector<ds::client> crm);
        ds::contract modify_contract(ds::contract contract, string client_id);
        ds::appointment modify_appointment(ds::appointment app);
};


       

        