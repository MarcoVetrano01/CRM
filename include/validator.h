#pragma once
#include "data_structure.h"
#include <vector>
#include <bits/stdc++.h>

namespace ds = data_structures;
using namespace std;

// Header file per la classe Validator, che contiene tutti i metodi per controllare che i dati inseriti dall'utente siano validi
class Validator{
    public:
        bool is_unique_email(vector<ds::client> clients, string email);
        bool is_unique_mobile(vector<ds::client> clients, string mobile);
        bool validate_email(vector<ds::client> clients, string email);
        bool validate_mobile(vector<ds::client> clients, string mobile);
        bool validate_name(string name);
        bool validate_surname(string surname);
        bool check_leap(int year);
        bool validate_date(ds::calendar_date gg_mm_aaaa);
        bool validate_time(ds::hour_minute t);
        string check_separator(string stringa);
};