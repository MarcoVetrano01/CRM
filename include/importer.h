#pragma once
#include <fstream>
#include <vector>
#include <bits/stdc++.h>
#include <filesystem>
#include "data_structure.h"

namespace fs = std::filesystem;
using namespace data_structures;

class Importer{
    public:
        void export_to_txt(vector<client> clients);
        vector<client> import_from_txt();
};

