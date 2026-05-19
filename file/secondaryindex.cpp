#include "secondaryindex.h"

SecondaryIndexManager::SecondaryIndexManager() {}

//parameterized constructor to pass the name of the file (Books.txt || Authors.txt)
SecondaryIndexManager::SecondaryIndexManager(string filename) {
    fileName = filename;
}

//write in the seecondary index file (SecondaryIndexAuthor.txt || SecondaryIndexBooks.txt)
void SecondaryIndexManager::writeSecondaryIndexToFile() {
    ofstream outfile(fileName, ios::out | ios::binary | ios::trunc);

    if (!outfile)        //if error print message and exit
    {
        cout << "Error opening file for writing! \n";
        return;
    }

    for (int i = 0; i < secondaryIndexList.size(); i++)  //if there is no error -> write in file
    {
        SecondaryIndexEntry sec = secondaryIndexList[i];
        outfile.write((char*)&sec, sizeof(sec));
    }

    cout << "Secondary Index File Saved Successfully. \n";
    outfile.close();
}

//read from the seecondary index file (SecondaryIndexAuthor.txt || SecondaryIndexBooks.txt)
void SecondaryIndexManager::readSecondaryIndexFromFile() {
    ifstream infile(fileName, ios::in | ios::binary);
    SecondaryIndexEntry sec;

    while (infile.read((char*)&sec, sizeof(sec)))
    {
        secondaryIndexList.push_back(sec);         //read and push in the secondary index vector 
    }

    if (secondaryIndexList.empty())
        cout << "Secondary index List is empty.\n";
    else
        cout << "Secondary Index File Saved Successfully. \n";
    infile.close();
}

//add new record in the secondary index list vector
void SecondaryIndexManager::addToSecondaryIndexList(int primaryid, char* keyvalue) {
    SecondaryIndexEntry NewIndex;

    strncpy_s(NewIndex.Key, keyvalue, 79);     //copy id value passed in the function to the primary index id

    NewIndex.id = primaryid;

    secondaryIndexList.push_back(NewIndex);
    
}

//compare the key i want to search with the keys in the secondary index list vector
int SecondaryIndexManager::searchSecondaryByKey(const char* searchkey) {
    for (auto i : secondaryIndexList)
    {
        if (strcmp(searchkey, i.Key) == 0)
            return i.id;
    }
    return -1;
}

//delete key (id and title || name) from secondary index list vector
void SecondaryIndexManager::deleteOldKeyFromSecondaryIndex(const char* oldKey) {
    for (int i = 0; i < secondaryIndexList.size(); i++)
    {
        if (strcmp(secondaryIndexList[i].Key, oldKey) == 0)
        {
            secondaryIndexList.erase(secondaryIndexList.begin() + i);
            return;
        }
    }
}

//update new value edit in the secondary index list 
void SecondaryIndexManager::updateSecondaryIndex(const char* oldKey, char* newKey, int primaryid) {
    deleteOldKeyFromSecondaryIndex(oldKey);         //delete old data then add the new data
    addToSecondaryIndexList(primaryid, newKey);
}
