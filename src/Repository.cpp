#include "Repository.h"
#include<iostream>
#include<string>
#include<fstream>

void Repository::init() {

    if (!exists(directory)) {
        fs::create_directory(directory);
        fs::create_directory(commit_path);
        fs::create_directory(staging);
        std::ofstream headfile(head);
        
        std::cout << "Repository Initialized Successfully";
    }

    
    else {
        std::cout << "Git is already initialized";
    }
    
}

int Repository::commitCount() {
    int count_commit = 0;
    
    if (fs::exists(commit_path) && fs::is_directory(commit_path)) {
        for (const auto &itr : fs::directory_iterator(commit_path)) {
            count_commit++;
        }
    }

    return count_commit;
}

int Repository::stagingCount() {
    int count_staging = 0;
    if (fs::exists(staging) && fs::is_directory(staging)) {
        for (const auto &itr : fs::directory_iterator(staging)) {
            count_staging++;
        }
    }

    return count_staging;
}

void Repository::status() {
    
    if (!fs::exists(".mygit")) {
        std::cerr<<"Repository Not Initialized.\nRun 'minigit init' first.\n";
        return;
    }

    std::cout << "Repository Status\n";
    std::cout << "Commit: " << commitCount() << std::endl;
    std::cout << "Staging: " << stagingCount() << std::endl;

}

void Repository::log() {
    std::ifstream commitStream(head);
    int last_commit;
    commitStream>>last_commit;

    std::cout << "Latest Commit : Commit" + std::to_string(last_commit) << "\n\n";
    
    for (int i = last_commit ; i>=0 ; i--) {
        fs::path commitFolder = commit_path / ("Commit" + std::to_string(i));

        if (fs::exists(commitFolder)) {
            std::cout << commitFolder.filename() << std::endl;
        }
    }
}


void Repository::add(const std::unordered_set<std::filesystem::path>& files) {
    if (!fs::is_directory(staging)) {
        std::cerr << "Use 'git init' before staging" << std::endl;
        return;
    }
    for (const auto &i : files) {
        fs::path dest = staging / i.filename();

        std::cout << "Source      : " << fs::absolute(i) << '\n';
        std::cout << "Destination : " << fs::absolute(dest) << '\n';

        std::cout << "Exists? " << fs::exists(dest) << '\n';
        fs::copy(i, dest, fs::copy_options::overwrite_existing);
        // if (fs::exists(i)) {
        //         fs::copy_file(i, staging / i.filename(), fs::copy_options::skip_existing);
        //         std::cout << i.filename() << " added successfully!" << std::endl;
        // }
        // else {
        //     std::cout << i.filename() << " Not Found!\n";
        // }
    }
}

void Repository::commit() {
    if (!fs::exists(commit_path)) {
        std::cerr<<"My not initialized Use 'mygit init' to initialize\n";
        return; 
    }
    if (stagingCount()==0) {
        std::cout << "No file staged yet!\n";
        return;
    }

    std::ifstream head_file = head;
    int commit_count = -1;
    head_file >> commit_count;

    std::string folder_name = "Commit" + std::to_string(++commit_count);
    fs::path commitFolder = commit_path / folder_name;
    fs::create_directory(commitFolder);

    bool commitStatus = true;

    for (const auto &i : fs::directory_iterator(staging)) {
        fs::path old = i.path();
        fs::path updated = commitFolder / old.filename();

        try{fs::copy(i , updated);}
        catch(fs::filesystem_error &e){
            std::cout << e.what(); 
            commitStatus = false;
        }
    }
    if (commitStatus==true){
    std::cout << "Committed Successfully!\n";
    std::ofstream head_file = head;
    head_file << commit_count;
    }

    else {
        std::cout << "Commit Failed!\n";
        fs::remove_all(commitFolder);
        return;
    }

    for (const auto& entry : fs::directory_iterator(staging))
    {
        fs::remove(entry.path());
    }
    
}