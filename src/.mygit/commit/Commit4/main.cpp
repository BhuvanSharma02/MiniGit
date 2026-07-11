#include "Repository.h"
#include <iostream>
#include <string>


int main (int argc, char* argv[]) {

    Repository repo;

    if (argc<2) {
        std::cout << "Missing Usage <Command>";
        return 0;
    }
    
    std::string command = argv[1];
    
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
        std::unordered_set<fs::path> files;
        for (int i = 2 ; i < argc ; ++i) {
            if (!files.count(argv[i])) {
                files.emplace(argv[i]);
            }
        }
        repo.add(files);
    }

    else if (command == "commit") {
        repo.commit();
    }

    else {
        std::cout << "Unknown Command: " << argv[1];
    }

    return 0;
}