#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstring>
using namespace std;

struct PrimaryIndex {
    int id, offset;
    bool operator<(const PrimaryIndex& pi) const {
        return id < pi.id;
    }
};

class PrimaryIndexManager {
private:
    string fileName;

public:
    vector<PrimaryIndex> primaryIndexList;

    PrimaryIndexManager(string fName);
    void addToPrimaryIndexList(PrimaryIndex& pi);
    void writePrimaryIndexToFile();
    void readPrimaryIndexFromFile();
    void deletePrimaryIndexList(int id);
    int  searchInPrimaryIndexList(int id);
};
