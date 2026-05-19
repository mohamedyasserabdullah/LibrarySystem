#pragma once
#include <iostream>
#include <fstream>
#include <cstring>
#include "primaryindex.h"
#include "secondaryindex.h"
#include "Author.h"
using namespace std;

extern PrimaryIndexManager  PrimaryBooksIndex;
extern SecondaryIndexManager SecondaryBooksIndex;

struct Book {
    int   Id;
    char  Title[100];
    char  Author[100];
    float price;

    void  readBook(bool is_for_update = false);
    void  displayBook();
    short calcLength();
};

void writeBookToFile(fstream& file, const Book& book);
void readBookFromFile(fstream& file, Book& book);
void displayAvailList(fstream& ioFile);
void addToTwoIndexFiles(Book B, short offset);
void addToTheEndOfFile(fstream& file, Book& B);
void FirstFitStrategy(fstream& file, Book& B);
void addNewBook(fstream& file, Book& B);
void displayAllBooks(fstream& file);
void displayTop5ById(fstream& file);
void updateBookDataById(fstream& file, const int& id, Book& book);
void updateBookDataByName(fstream& file, char* title);
void SearchById(fstream& file, const int& id);
void SearchByName(fstream& file, char* title);
void deleteRecordById(fstream& file, int id);
void deleteRecordByName(fstream& file, const char* title);
