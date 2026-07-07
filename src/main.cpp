#include "Repository.h"
#include <iostream>
#include <string>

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

    else {
        cout << "Unknown Command: " << argv[1];
    }

    return 0;
}