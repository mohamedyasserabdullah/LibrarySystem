#pragma once
#include <iostream>
#include <fstream>
#include <cstring>
#include "primaryindex.h"
#include "secondaryindex.h"
using namespace std;

extern PrimaryIndexManager  PrimaryAuthorIndex;
extern SecondaryIndexManager SecondaryAuthorIndex;

void clearInputBuffer();

struct Author {
    int   Id;
    char  Name[100];
    char  Email[100];
    short Age;

    void  readAuthor(bool is_for_update = false);
    void  displayAuthor();
    short calcLength();
};

void writeAuthorToFile(fstream& file, const Author& author);
void readAuthorFromFile(fstream& file, Author& author);
void addToTwoIndexFiles(Author author, short offset);
void addToTheEndOfFile(fstream& file, Author& author);
void FirstFitStrategy(fstream& file, Author& author);
void addNewAuthor(fstream& file, Author& author);
void displayAllAuthors(fstream& file);
void displayTop5AuthorsById(fstream& file);
void updateAuthorDataById(fstream& file, const int& id, Author& author);
void updateAuthorDataByName(fstream& file, char* name);
void SearchAuthorById(fstream& file, const int& id);
void SearchAuthorByName(fstream& file, char* name);
void deleteAuthorRecordById(fstream& file, int id);
void deleteAuthorRecordByName(fstream& file, const char* name);
