#include "Repository.h"
#include <iostream>
#include <string>
#include <filesystem>
#include <vector>
using namespace std;

int main (int argc, char* argv[]) {

    Repository repo;

    if (argc<2) {
        cout << "Missing Usage <Command>";
        return 0;
    }
    
    string command = argv[1];
    
    if (command == "init") {
        repo.init();
    }

    else if (command == "status") {
        repo.status();
    }

    else if (command == "log") {
        repo.log();
    }

    else if (command == "add") {
        vector<std::filesystem::path> files;
        for (int i = 2 ; i < argc ; ++i) {
            files.emplace_back(argv[i]);
        }
        repo.add(files);
    }

    else {
        cout << "Unknown Command: " << argv[1];
    }

    return 0;
}