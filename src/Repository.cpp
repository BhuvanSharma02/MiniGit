#include "Repository.h"
#include<iostream>
#include<string>
#include<fstream>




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

    fs::path commit = ".mygit/commit";
    fs::path staging = ".mygit/staging";

    int count_commit = 0;
    int count_staging = 0;
    if (fs::exists(commit) && fs::is_directory(commit)) {
        for (const auto &itr : fs::directory_iterator(commit)) {
            count_commit++;
        }
    }

    if (fs::exists(staging) && fs::is_directory(staging)) {
        for (const auto &itr : fs::directory_iterator(staging)) {
            count_staging++;
        }
    }

    std::cout << "Repository Status\n";
    std::cout << "Commit: " << count_commit << std::endl;
    std::cout << "Staging: " << count_staging << std::endl;

}

void Repository::log() {
    std::cout << "Repository Log";
}


void Repository::add(const std::vector<std::filesystem::path>& files) {
    fs::path staging = ".mygit/staging";
    if (!fs::is_directory(staging)) {
        std::cerr << "Use 'git init' before staging" << std::endl;
        return;
    }
    for (auto i : files) {
        if (fs::exists(i)) {
            if (!fs::exists(staging / i.filename())){
                fs::copy(i, staging / i.filename(), fs::copy_options::skip_existing);
                std::cout << i.filename() << " added successfully!" << std::endl;}
            else {
                std::cout << i.filename() << " already staged.\n";
            }
        }
        else {
            std::cout << i.filename() << " Not Found!\n";
        }
    }
}