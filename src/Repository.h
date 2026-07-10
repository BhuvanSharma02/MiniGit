#ifndef REPOSITORY_H
#define REPOSITORY_H

#include<filesystem>
#include<vector>
namespace fs = std::filesystem;

class Repository {

    public:

    void init();
    void status();
    void log();
    void add(const std::vector<fs::path> &files);

};

#endif
