#include "Repository.h"
#include<iostream>
#include<string>
#include<filesystem>
#include<fstream>

namespace fs = std::filesystem;

void Repository::init() {

    
    fs::path directory = ".mygit";
    fs::path commit = ".mygit/commit";
    fs::path staging = ".mygit/staging";
    fs::path head = ".mygit/head";
    
    
    if (!exists(directory)) {
        fs::create_directory(directory);
        fs::create_directory(commit);
        fs::create_directory(staging);
        std::ofstream headfile(head);
        
        std::cout << "Repository Initialized Successfully";
    }

    
    else {
        std::cout << "Git is already initialized";
    }
    
}

void Repository::status() {
    
    if (!fs::exists(".mygit")) {
        std::cerr<<"Repository Not Initialized.\nRun 'minigit init' first.\n";
        return;
    }

    std::cout << "Repository Status/\n";
}

void Repository::log() {
    std::cout << "Repository Log";
}