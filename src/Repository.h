#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <algorithm>
#include <filesystem>
#include <vector>
#include <unordered_set>

namespace fs = std::filesystem;

class Repository {

    const fs::path directory = ".mygit";
    const fs::path commit_path = ".mygit/commit";
    const fs::path staging = ".mygit/staging";
    const fs::path head = ".mygit/HEAD";

    public:

    void init();
    void status();
    void log();
    void add(const std::unordered_set<fs::path> &files);
    void commit();
    int stagingCount();
    int commitCount();

};

#endif
