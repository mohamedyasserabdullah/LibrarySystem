#include "primaryindex.h"

PrimaryIndexManager::PrimaryIndexManager(string fName) {
    fileName = fName;
}

void PrimaryIndexManager::addToPrimaryIndexList(PrimaryIndex& pi) {
    primaryIndexList.push_back(pi);
    sort(primaryIndexList.begin(), primaryIndexList.end());
}

void PrimaryIndexManager::writePrimaryIndexToFile() {
    ofstream outFile(fileName, ios::out | ios::binary | ios::trunc);

    //write each idex entry to the file
    for (auto pi : primaryIndexList) {
        outFile.write((char*)&pi, sizeof(PrimaryIndex));
    }

    cout << "Primary index written successfully.\n";
    outFile.close();
}

void PrimaryIndexManager::readPrimaryIndexFromFile() {
    ifstream inFile(fileName, ios::in | ios::binary);

    PrimaryIndex pi;
    //read until the end of file
    while (inFile.read((char*)&pi, sizeof(PrimaryIndex))) {
        primaryIndexList.push_back(pi);
    }
    //check if file empthy or not
    if (primaryIndexList.empty())
        cout << "Primary index List is empty.\n";
    else
        cout << "Primary index loaded successfully. Total records: " << primaryIndexList.size() << endl;
    inFile.close();
}

void PrimaryIndexManager::deletePrimaryIndexList(int id) {
    int low = 0, high = primaryIndexList.size() - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        //if id found,remove it
        if (primaryIndexList[mid].id == id) {
            primaryIndexList.erase(primaryIndexList.begin() + mid);
            return;
        }
        else if (primaryIndexList[mid].id > id)
            high = mid - 1;
        else
            low = mid + 1;
    }
}

int PrimaryIndexManager::searchInPrimaryIndexList(int id) {
    int low = 0, high = primaryIndexList.size() - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        //when found it, return offset
        if (primaryIndexList[mid].id == id)
            return primaryIndexList[mid].offset;

        else if (primaryIndexList[mid].id > id)
            high = mid - 1;
        else
            low = mid + 1;
    }

    return -1;
}
