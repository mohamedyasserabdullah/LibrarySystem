#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstring>
#include "primaryindex.h"
#include "secondaryindex.h"
#include "Author.h"
#include "Book.h"

using namespace std;

void BookMenu(fstream& bookfile) {

	short head;
	bookfile.seekg(0, ios::end);
	if (bookfile.tellg() == 0)
	{
		head = -1;
		bookfile.write((char*)&head, sizeof(head));
	}
	bookfile.seekg(sizeof(short), ios::beg);

	int choice;
	do {
		cout << "=========================================";
		displayAvailList(bookfile);
		cout << "1.Add New Book.\n";
		cout << "2.Display All Books.\n";
		cout << "3.Display Top 5 Books.\n";
		cout << "4.Search by Id.\n";
		cout << "5.Search by name.\n";
		cout << "6.Update Record by Id.\n";
		cout << "7.Update Record by name.\n";
		cout << "8.Delete Record by Id.\n";
		cout << "9.Delete Record by Name.\n";
		cout << "0.Back\n";
		cout << "Enter Choice : ";
		cin >> choice;
		Book B;
		int id;
		switch (choice)
		{
		case 1:
			B.readBook(false);
			addNewBook(bookfile, B);
			break;
		case 2:
			displayAllBooks(bookfile);
			break;
		case 3:
			displayTop5ById(bookfile);
			break;
		case 4:
			cout << "Enter Book Id: ";
			cin >> id;
			SearchById(bookfile, id);
			break;
		case 5:
			char title[100];
			cout << "Enter Book Title: ";
			clearInputBuffer();
			cin.getline(title, 100);
			SearchByName(bookfile, title);
			break;
		case 6:
			cout << "Enter Book Id: ";
			cin >> id;
			updateBookDataById(bookfile, id, B);
			break;
		case 7:
			char updateTitle[100];
			cout << "Enter Book Title: ";
			clearInputBuffer();
			cin.getline(updateTitle, 100);
			updateBookDataByName(bookfile, updateTitle);
			break;
		case 8:
			cout << "Enter Book Id: ";
			cin >> id;
			deleteRecordById(bookfile, id);
			break;
		case 9:
			char deleteTitle[100];
			cout << "Enter Book Title: ";
			clearInputBuffer();
			cin.getline(deleteTitle, 100);
			deleteRecordByName(bookfile, deleteTitle);
			break;
		case 0:
			return;
		default:
			cout << "Error choice, Please Enter Right Choice.\n";
			break;
		}

		if (choice != 0) {
			system("pause");
			system("cls");
		}
		bookfile.clear();

	} while (choice != 0);
}

void AuthorMenu(fstream& authorfile) {
	short head;
	authorfile.seekg(0, ios::end);
	if (authorfile.tellg() == 0)
	{
		head = -1;
		authorfile.write((char*)&head, sizeof(head));
	}
	authorfile.seekg(sizeof(short), ios::beg);
	int choice;
	do {
		cout << "1.Add New Author.\n";
		cout << "2.Display All Author.\n";
		cout << "3.Display Top 5 Author.\n";
		cout << "4.Search by Id.\n";
		cout << "5.Search by name.\n";
		cout << "6.Update Record by Id.\n";
		cout << "7.Update Record by name.\n";
		cout << "8.Delete Record by Id.\n";
		cout << "9.Delete Record by Name.\n";
		cout << "0.Back\n";
		cout << "Enter Choice : ";
		cin >> choice;
		Author A;
		int id;
		switch (choice)
		{
		case 1:
			A.readAuthor(false);
			addNewAuthor(authorfile, A);
			break;
		case 2:
			displayAllAuthors(authorfile);
			break;
		case 3:
			displayTop5AuthorsById(authorfile);
			break;
		case 4:
			cout << "Enter Author Id: ";
			cin >> id;
			SearchAuthorById(authorfile, id);
			break;
		case 5:
			char Name[100];
			cout << "Enter Author Name: ";
			clearInputBuffer();
			cin.getline(Name, 100);
			SearchAuthorByName(authorfile, Name);
			break;
		case 6:
			cout << "Enter Author Id: ";
			cin >> id;
			updateAuthorDataById(authorfile, id, A);
			break;
		case 7:
			char updateName[100];
			cout << "Enter Author Title: ";
			clearInputBuffer();
			cin.getline(updateName, 100);
			updateAuthorDataByName(authorfile, updateName);
			break;
		case 8:
			cout << "Enter Author Id: ";
			cin >> id;
			deleteAuthorRecordById(authorfile, id);
			break;
		case 9:
			char deleteName[100];
			cout << "Enter Author Title: ";
			clearInputBuffer();
			cin.getline(deleteName, 100);
			deleteAuthorRecordByName(authorfile, deleteName);
			break;
		case 0:
			return;
		default:
			cout << "Error choice, Please Enter Right Choice.\n";
			break;
		}

		if (choice != 0) {
			system("pause");
			system("cls");
		}
		authorfile.clear();

	} while (choice != 0);
}

int main() {
	fstream bookfile, authorfile;

	bookfile.open("Books.txt", ios::binary | ios::in | ios::out);
	authorfile.open("Authors.txt", ios::binary | ios::in | ios::out);
	PrimaryBooksIndex.readPrimaryIndexFromFile();
	SecondaryBooksIndex.readSecondaryIndexFromFile();
	PrimaryAuthorIndex.readPrimaryIndexFromFile();
	SecondaryAuthorIndex.readSecondaryIndexFromFile();

	int choice;
	do {
		cout << "======Main Menu ======\n";
		cout << "1.Books Menu.\n";
		cout << "2.Authors Menu.\n";
		cout << "0.Exit.\n";
		cin >> choice;

		switch (choice) {
		case 1: BookMenu(bookfile);   break;
		case 2: AuthorMenu(authorfile); break;
		case 0: cout << "Good Bye!\n"; break;
		default: break;
		}
		if (choice != 0) {
			system("pause");
			system("cls");
		}
	} while (choice != 0);

	PrimaryBooksIndex.writePrimaryIndexToFile();
	SecondaryBooksIndex.writeSecondaryIndexToFile();

	PrimaryAuthorIndex.writePrimaryIndexToFile();
	SecondaryAuthorIndex.writeSecondaryIndexToFile();
	bookfile.close();
	authorfile.close();

	return 0;
}
