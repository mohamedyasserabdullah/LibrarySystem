#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstring>
using namespace std;

struct SecondaryIndexEntry {
    char Key[100];  //secondary index (title || name)
    int  id;        //id that will go to the primary index
};

class SecondaryIndexManager {
private:
    vector<SecondaryIndexEntry> secondaryIndexList;
    string fileName;     //book file || member file will be passed here

public:
    SecondaryIndexManager();
    SecondaryIndexManager(string filename);

    void writeSecondaryIndexToFile();
    void readSecondaryIndexFromFile();
    void addToSecondaryIndexList(int primaryid, char* keyvalue);
    int  searchSecondaryByKey(const char* searchkey);
    void deleteOldKeyFromSecondaryIndex(const char* oldKey);
    void updateSecondaryIndex(const char* oldKey, char* newKey, int primaryid);
};
