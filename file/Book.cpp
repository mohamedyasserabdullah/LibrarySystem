#include "Book.h"

PrimaryIndexManager  PrimaryBooksIndex("PrimaryIndexBooks.txt");
SecondaryIndexManager SecondaryBooksIndex("SecondaryIndexBooks.txt");

void Book::readBook(bool is_for_update) {
	cout << "======= Add New Book =======";
	if (!is_for_update)
	{
		int tempId;
		cout << "\nEnter Book ID : ";
		cin >> tempId;

		while (true) {//Check If Id is existed or not
			if (PrimaryBooksIndex.searchInPrimaryIndexList(tempId) != -1) {
				cout << "Error: Id Already Exists , Enter A Unique Id.\n";
				cin >> tempId;
			}
			else {
				Id = tempId;
				break;
			}
		}
	}
	cout << "\nEnter Book Title : ";
	clearInputBuffer();
	cin.getline(Title, 100);

	cout << "\nEnter Author Name : ";
	clearInputBuffer();
	cin.getline(Author, 100);

	cout << "\n Enter Book Price : ";
	cin >> price;
}

void Book::displayBook() {
	cout << "Book Id: " << Id << endl;
	cout << "Book Title: " << Title << endl;
	cout << "Book Author: " << Author << endl;
	cout << "Book Price: " << price << endl;
	cout << "==================================\n";
}

// id len title len author price
short Book::calcLength() {
	short fixedlen = sizeof(int) + sizeof(float);
	short varlen = strlen(Title) + strlen(Author);
	short lengthIndicator = 2 * sizeof(short);

	return lengthIndicator + fixedlen + varlen;
}

//write data of book in the file with binary way
void writeBookToFile(fstream& file, const Book& book) {
	file.write((char*)&book.Id, sizeof(book.Id));

	short len = strlen(book.Title);
	file.write((char*)&len, sizeof(len));
	file.write(book.Title, len);

	len = strlen(book.Author);
	file.write((char*)&len, sizeof(len));
	file.write(book.Author, len);

	file.write((char*)&book.price, sizeof(book.price));
}

void displayAvailList(fstream& ioFile)
{
	ioFile.seekg(0);

	short header;
	ioFile.read((char*)&header, sizeof(short));

	cout << "\n----- Avail List -----\n";

	if (header == -1)
	{
		cout << "Avail list is empty\n";
		return;
	}

	short currentPos = header;
	cout << header;
	while (currentPos != -1)
	{
		cout << "Offset : " << currentPos;
		ioFile.seekg(currentPos + sizeof(int) + sizeof(short) + sizeof(char)); // skip id + len + '*'
		short nextDeleted;
		ioFile.read((char*)&nextDeleted, sizeof(nextDeleted));
		short deletedSize;
		ioFile.read((char*)&deletedSize, sizeof(deletedSize));

		cout << " | Size : " << deletedSize;
		cout << " | Next : " << nextDeleted << endl;

		currentPos = nextDeleted;
	}
	cout << "----------------------\n\n";
}

//read data of book from the file 
void readBookFromFile(fstream& file, Book& book) {

	file.read((char*)&book.Id, sizeof(book.Id));

	short len;
	file.read((char*)&len, sizeof(len));
	file.read(book.Title, len);
	book.Title[len] = '\0';

	file.read((char*)&len, sizeof(len));
	file.read(book.Author, len);
	book.Author[len] = '\0';
	file.read((char*)&book.price, sizeof(book.price));
}

//addtotwoindexfiles
void addToTwoIndexFiles(Book B, short offset) {
	// make objects from primary index and secondry index 
	PrimaryIndex pi;
	pi.id = B.Id;
	pi.offset = offset;
	// add to primary and secondry
	PrimaryBooksIndex.addToPrimaryIndexList(pi);
	SecondaryBooksIndex.addToSecondaryIndexList(B.Id, B.Title);
}

//addToTheEndofFile
void addToTheEndOfFile(fstream& file, Book& B) {
	//move to the end of file and add
	file.seekp(0, ios::end);

	addToTwoIndexFiles(B, (short)file.tellp());

	writeBookToFile(file, B);
}

//firstFitStrategy
void FirstFitStrategy(fstream& file, Book& B) {
	//read the header
	file.seekg(0, ios::beg);
	short head;
	file.read((char*)&head, sizeof(head));

	if (head == -1) {    //there is no deleted records
		addToTheEndOfFile(file, B);
	}
	else {
		// before deleted  id(int) len(short) title len Author price(float)
		// after deleted id len * next Size

		short currentpos = head;
		short prevpos = -1;
		short nextdeletedrecord;

		short sizeof_targetrecrod = B.calcLength();
		short sizeof_currentrecord;

		while (currentpos != -1) {
			// id len * next size 
			//move to the deleted record
			file.seekg(currentpos + sizeof(int) + sizeof(short) + sizeof(char));
			// move to to read the pos of the next deleted record
			file.read((char*)&nextdeletedrecord, sizeof(nextdeletedrecord));

			file.read((char*)&sizeof_currentrecord, sizeof(sizeof_currentrecord));
			if (sizeof_currentrecord >= sizeof_targetrecrod) {//compare if the new record can put in the deleted record or not
				//move to the first byte of the deleted record to write the new record
				file.seekp(currentpos);
				addToTwoIndexFiles(B, currentpos);// add the new record
				writeBookToFile(file, B);
				//if the new record is smaller than the deleted record we will put # in the remaining space 
				int padding = sizeof_currentrecord - sizeof_targetrecrod;
				while (padding--) { file.put('#'); }

				if (prevpos == -1) {//if the deleted record is the first record in the deleted list we will update the header to point to the next deleted record
					file.seekp(0, ios::beg);
					file.write((char*)&nextdeletedrecord, sizeof(nextdeletedrecord));
				}
				else {
					//if the deleted record is not the first record in the deleted list we will update the previous deleted record to point to the next deleted record
					file.seekp(prevpos + sizeof(int) + sizeof(short) + sizeof(char));
					file.write((char*)&nextdeletedrecord, sizeof(nextdeletedrecord));
				}
				return;
			}
			prevpos = currentpos;
			currentpos = nextdeletedrecord;
		}
		//if there is no deleted record that can fit the new record we will add it to the end of the file
		addToTheEndOfFile(file, B);
	}
}

//addNewBook
void addNewBook(fstream& file, Book& B) {
	// make id is unique
	FirstFitStrategy(file, B);
	cout << "\n******* Book Added Successfully *******\n";
}

//dispalyAllBooks
void displayAllBooks(fstream& file)
{
	Book b;

	cout << "========= All Books =========\n";
	// loop through all records in the primary index
	for (int i = 0; i < PrimaryBooksIndex.primaryIndexList.size(); i++)
	{   // get offset of current book
		int offset = PrimaryBooksIndex.primaryIndexList[i].offset;
		file.seekg(offset);
		readBookFromFile(file, b);

		b.displayBook();
	}
}

//displayTop5Books
void displayTop5ById(fstream& file)
{
	Book b;

	cout << "====== Top 5 Books By ID ======\n";

	int count = 0;    // counter to limit books to 5

	// loop through index until we display 5 books
	for (int i = 0; i < PrimaryBooksIndex.primaryIndexList.size() && count < 5; i++)
	{
		file.seekg(PrimaryBooksIndex.primaryIndexList[i].offset);    // go to book position
		readBookFromFile(file, b);

		b.displayBook();
		count++;
	}
}

//********update by id*******//
void updateBookDataById(fstream& file, const int& id, Book& book) {
	//get the position of the needed updated record
	int offset = PrimaryBooksIndex.searchInPrimaryIndexList(id);
	if (offset == -1) {
		cout << "******* Id Not Founded *******\n" << endl;
		return;
	}

	file.seekg(offset, ios::beg);
	readBookFromFile(file, book);

	//store length of current record
	short oldlen = book.calcLength();

	cout << "Current Book:\n";
	book.displayBook();
	char* oldname = book.Title;
	cout << "Edit Book: \n";
	book.readBook(true);
	cout << "New Edited Book:\n";
	book.displayBook();
	SecondaryBooksIndex.updateSecondaryIndex(oldname, book.Title, book.Id);
	short newlen = book.calcLength();

	// case 1: new record size is smaller or equal write the new record in the same position
	if (oldlen >= newlen) {

		file.seekp(offset, ios::beg);
		writeBookToFile(file, book);
		// if the new record is smaller than old record fill the remaining space with #
		short padding = oldlen - newlen;
		while (padding--)
			file.put('#');
	}

	// case 2: new record is larger (cannot fit in same space)
	else {
		//read the current header (points to first deleted record or -1 if none)
		file.seekg(0, ios::beg);
		short head;
		file.read((char*)&head, sizeof(head));

		// mark the old record as deleted by writing '*' after ID and length indicator
		file.seekp(offset + sizeof(int) + sizeof(short), ios::beg);
		file.put('*');
		// write the current header value (will be next deleted record pointer)
		file.write((char*)&head, sizeof(head));
		// update the  header to point to the new deleted record 
		file.seekp(0, ios::beg);
		file.write((char*)&offset, sizeof(offset));
		// delete indexes
		PrimaryBooksIndex.deletePrimaryIndexList(book.Id);
		SecondaryBooksIndex.deleteOldKeyFromSecondaryIndex(book.Title);
		FirstFitStrategy(file, book); // find a suitable space to write the new record 

		cout << "\n******* book updated successfully *******\n";
	}
}

//******* update by name ************//
void updateBookDataByName(fstream& file, char* title)
{
	Book b;
	//search in secondary index to get the id by name
	int id = SecondaryBooksIndex.searchSecondaryByKey(title);

	if (id == -1) {
		cout << "******* Name not found *******\n";
		return;
	}
	updateBookDataById(file, id, b);
	SecondaryBooksIndex.updateSecondaryIndex(title, b.Title, id); // update secondary index with the new name
}

//********** search *********//
void SearchById(fstream& file, const int& id) {
	Book book;
	int offset = PrimaryBooksIndex.searchInPrimaryIndexList(id);
	if (offset == -1)
		cout << "******* Id Not Founded *******\n" << endl;
	else {
		file.seekg(offset, ios::beg);
		readBookFromFile(file, book);
		cout << "******* Book found *******\n";
		book.displayBook();
	}
}

void SearchByName(fstream& file, char* title) {
	Book book;
	//search in secondary index to get the id by name
	int id = SecondaryBooksIndex.searchSecondaryByKey(title);
	if (id == -1) {
		cout << "******* Name Not Founded *******\n" << endl;
		return;
	}
	SearchById(file, id);
}

//deleteRecordById
void deleteRecordById(fstream& file, int id)
{
	// Move to beginning of file to read the head of avail list
	file.seekg(0, ios::beg);
	short head;
	file.read((char*)&head, sizeof(head));

	// Search for the record's offset in the primary index using the given ID
	int offset = PrimaryBooksIndex.searchInPrimaryIndexList(id);

	if (offset == -1) {
		cout << "******* Id Not Founded *******\n" << endl;
		return;
	}
	// id len Title len Author price
	// Read the book record at the found offset and calculate its length
	Book b;
	file.seekg(offset);
	readBookFromFile(file, b);
	short len = b.calcLength();

	// Skip ID and length fields to reach the deletion marker position
	file.seekp(offset + sizeof(int) + sizeof(short));
	file.put('*');

	// Write the cuurenthead head (linking this deleted record into the avail list)
	file.write((char*)&head, sizeof(head));

	// Store record length so the avail list knows how much space can be reused
	file.write((char*)&len, sizeof(len));

	// Update the  head at the start of the file to this record's offset
	file.seekp(0, ios::beg);
	file.write((char*)&offset, sizeof(offset));

	// Remove the record from both primary and secondary indexes
	PrimaryBooksIndex.deletePrimaryIndexList(id);
	SecondaryBooksIndex.deleteOldKeyFromSecondaryIndex(b.Title);

	cout << "******* Record deleted successfully *******\n";
}

//Delete record using title
void deleteRecordByName(fstream& file, const char* title)
{
	// Look up the book's ID from the secondary index using the title
	int id = SecondaryBooksIndex.searchSecondaryByKey(title);

	if (id == -1)
	{
		cout << "******* Name Not Founded *******\n";
		return;
	}

	deleteRecordById(file, id);
}
