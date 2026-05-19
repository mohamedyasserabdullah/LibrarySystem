#include "Author.h"

PrimaryIndexManager  PrimaryAuthorIndex("PrimaryIndexAuthor.txt");
SecondaryIndexManager SecondaryAuthorIndex("SecondaryIndexAuthor.txt");

void clearInputBuffer() {
	if (cin.peek() == '\n')
		cin.ignore(1, '\n');
}

void Author::readAuthor(bool is_for_update)
{
	cout << "======= Add New Author =======";
	if (!is_for_update)
	{
		int tempId;
		cout << "\nEnter Author ID : ";
		cin >> tempId;

		while (true) {                    //Check If Id is existed or not
			if (PrimaryAuthorIndex.searchInPrimaryIndexList(tempId) != -1) {
				cout << "Error: Id Already Exists , Enter A Unique Id.\n";
				cin >> tempId;
			}
			else {
				Id = tempId;
				break;
			}
		}
	}
	cout << "\nEnter Author Name : ";
	clearInputBuffer();
	cin.getline(Name, 100);

	cout << "\nEnter Author Email : ";
	clearInputBuffer();
	cin.getline(Email, 100);

	cout << "\n Enter Author Age : ";
	cin >> Age;
}

void Author::displayAuthor()
{
	cout << "Author Id: " << Id << endl;
	cout << "Author Name: " << Name << endl;
	cout << "Author Email: " << Email << endl;
	cout << "Author Age: " << Age << endl;
	cout << "==================================\n";
}

short Author::calcLength()
{
	short fixedlen = sizeof(int) + sizeof(short);  //length of id & age
	short varlen = strlen(Name) + strlen(Email);
	short lengthIndicator = 2 * sizeof(short);

	return lengthIndicator + fixedlen + varlen;
}

//write data of Author in the file with binary way
void writeAuthorToFile(fstream& file, const Author& author)
{
	file.write((char*)&author.Id, sizeof(author.Id));

	short len = strlen(author.Name);
	file.write((char*)&len, sizeof(len));
	file.write(author.Name, len);

	len = strlen(author.Email);
	file.write((char*)&len, sizeof(len));
	file.write(author.Email, len);

	file.write((char*)&author.Age, sizeof(author.Age));
}

//read data of book from the file 
void readAuthorFromFile(fstream& file, Author& author)
{
	file.read((char*)&author.Id, sizeof(author.Id));

	short len;
	file.read((char*)&len, sizeof(len));
	file.read(author.Name, len);
	author.Name[len] = '\0';

	file.read((char*)&len, sizeof(len));
	file.read(author.Email, len);
	author.Email[len] = '\0';

	file.read((char*)&author.Age, sizeof(author.Age));
}

//addtotwoindexfiles
void addToTwoIndexFiles(Author author, short offset)
{
	PrimaryIndex pi;
	pi.id = author.Id;
	pi.offset = offset;
	// add to primary and secondry
	PrimaryAuthorIndex.addToPrimaryIndexList(pi);
	SecondaryAuthorIndex.addToSecondaryIndexList(author.Id, author.Name);
}

//addToTheEndofFile
void addToTheEndOfFile(fstream& file, Author& author)
{
	//move to the end of file and add
	file.seekp(0, ios::end);

	addToTwoIndexFiles(author, (short)file.tellp());

	writeAuthorToFile(file, author);
}

//firstFitStrategy
void FirstFitStrategy(fstream& file, Author& author)
{
	//read the header
	file.seekg(0, ios::beg);
	short head;
	file.read((char*)&head, sizeof(head));

	if (head == -1) {    //there is no deleted records
		addToTheEndOfFile(file, author);
	}
	else {
		// before deleted  id(int) len(short) Name len(short) Email Age
		// after deleted id len * next Size

		short currentpos = head;
		short prevpos = -1;
		short nextdeletedrecord;

		short sizeof_targetrecrod = author.calcLength();
		short sizeof_currentrecord;

		while (currentpos != -1) {
			// id len * next size 
			//move to the deleted record
			file.seekg(currentpos + sizeof(int) + sizeof(short) + sizeof(char));
			// move to to read the pos of the next deleted record
			file.read((char*)&nextdeletedrecord, sizeof(nextdeletedrecord));

			file.read((char*)&sizeof_currentrecord, sizeof(sizeof_currentrecord));
			if (sizeof_currentrecord >= sizeof_targetrecrod)
			{  //compare if the new record can put in the deleted record or not
				//move to the first byte of the deleted record to write the new record
				file.seekp(currentpos);
				addToTwoIndexFiles(author, currentpos);// add the new record
				writeAuthorToFile(file, author);
				//if the new record is smaller than the deleted record we will put # in the remaining space 
				short padding = sizeof_currentrecord - sizeof_targetrecrod;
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
		addToTheEndOfFile(file, author);
	}
}

//addNewAuthor
void addNewAuthor(fstream& file, Author& author) {
	// make id is unique
	FirstFitStrategy(file, author);
	cout << "\n******* Author Added Successfully *******\n";
}

//dispalyAllAuthors
void displayAllAuthors(fstream& file)
{
	Author author;

	cout << "========= All Authors =========\n";
	// loop through all records in the primary index 
	for (int i = 0; i < PrimaryAuthorIndex.primaryIndexList.size(); i++)
	{
		//get the position of the record and go to it and read it 
		int offset = PrimaryAuthorIndex.primaryIndexList[i].offset;
		file.seekg(offset);
		readAuthorFromFile(file, author);

		author.displayAuthor();
	}
}

//displayTop5Authors
void displayTop5AuthorsById(fstream& file)
{
	Author author;

	cout << "====== Top 5 Authors By ID ======\n";

	int count = 0;      // counter to limit books to 5

	for (int i = 0; i < PrimaryAuthorIndex.primaryIndexList.size() && count < 5; i++)
	{
		file.seekg(PrimaryAuthorIndex.primaryIndexList[i].offset);
		readAuthorFromFile(file, author);

		author.displayAuthor();
		count++;
	}
}

//********update by id*******//
void updateAuthorDataById(fstream& file, const int& id, Author& author) {
	//get the position of the needed updated record
	int offset = PrimaryAuthorIndex.searchInPrimaryIndexList(id);

	if (offset == -1) {//recrod not found
		cout << "******* Id Not Founded *******\n" << endl;
		return;
	}

	file.seekg(offset, ios::beg);
	readAuthorFromFile(file, author);

	//store length of current record
	short oldlen = author.calcLength();

	cout << "Current Author:\n";

	author.displayAuthor();
	char* oldname = author.Name;
	cout << "Edit Author: \n";
	author.readAuthor(true);
	cout << "New Edited Author:\n";
	author.displayAuthor();
	SecondaryAuthorIndex.updateSecondaryIndex(oldname, author.Name, author.Id);
	short newlen = author.calcLength();

	// case 1: new record size is smaller or equal write the new record in the same position
	if (oldlen >= newlen) {

		file.seekp(offset, ios::beg);
		writeAuthorToFile(file, author);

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
		// write the old header value (next deleted record pointer) after the '*'
		file.write((char*)&head, sizeof(head));
		// update the file header to point to the new deleted record 
		file.seekp(0, ios::beg);
		file.write((char*)&offset, sizeof(offset));
		// delete indexes
		PrimaryAuthorIndex.deletePrimaryIndexList(author.Id);
		SecondaryAuthorIndex.deleteOldKeyFromSecondaryIndex(author.Name);
		FirstFitStrategy(file, author); // find a suitable space to write the new record 

		cout << "\n******* Author updated successfully *******\n";
	}
}

//******* update by name ************//
void updateAuthorDataByName(fstream& file, char* name)
{
	Author author;
	//search in secondary index to get the id by name
	int id = SecondaryAuthorIndex.searchSecondaryByKey(name);

	if (id == -1) {
		cout << "******* Name not found *******\n";
		return;
	}
	updateAuthorDataById(file, id, author);
	SecondaryAuthorIndex.updateSecondaryIndex(name, author.Name, id); // update secondary index with the new name
}

//********** search *********//
void SearchAuthorById(fstream& file, const int& id)
{
	Author author;
	int offset = PrimaryAuthorIndex.searchInPrimaryIndexList(id);
	if (offset == -1)
		cout << "******* Id Not Founded *******\n" << endl;
	else {
		file.seekg(offset, ios::beg);
		readAuthorFromFile(file, author);
		cout << "******* Author found *******\n";
		author.displayAuthor();
	}
}

void SearchAuthorByName(fstream& file, char* name)
{
	Author author;
	//search in secondary index to get the id by name
	int id = SecondaryAuthorIndex.searchSecondaryByKey(name);
	if (id == -1) {
		cout << "******* Author Name Not Founded *******\n" << endl;
		return;
	}
	SearchAuthorById(file, id);
}

//deleteRecordById
void deleteAuthorRecordById(fstream& file, int id)
{
	// Move to beginning of file and read the avail list head
	file.seekg(0, ios::beg);
	short head;
	file.read((char*)&head, sizeof(head));

	// Search for the record's offset in the primary index using the given ID
	int offset = PrimaryAuthorIndex.searchInPrimaryIndexList(id);
	if (offset == -1) {
		cout << "******* Id Not Founded *******\n" << endl;
		return;
	}

	// Read the book record at the found offset and calculate its length
	Author author;
	file.seekg(offset);
	readAuthorFromFile(file, author);
	short len = author.calcLength();

	// Skip ID and length fields to reach the deletion marker position
	file.seekp(offset + sizeof(int) + sizeof(short));
	file.put('*');

	// Write the old avail list head (linking this deleted record into the avail list)
	file.write((char*)&head, sizeof(head));

	// Store record length so the avail list knows how much space can be reused
	file.write((char*)&len, sizeof(len));

	// Update the avail list head at the start of the file to this record's offset
	file.seekp(0, ios::beg);
	file.write((char*)&offset, sizeof(offset));

	// Remove the record from both primary and secondary indexes
	PrimaryAuthorIndex.deletePrimaryIndexList(id);
	SecondaryAuthorIndex.deleteOldKeyFromSecondaryIndex(author.Name);

	cout << "******* Record deleted successfully *******\n";
}

//Delete record using name
void deleteAuthorRecordByName(fstream& file, const char* title)
{   // Look up the book's ID from the secondary index using the name
	int id = SecondaryAuthorIndex.searchSecondaryByKey(title);

	if (id == -1)
	{
		cout << "******* Author Name Not Founded *******\n";
		return;
	}

	deleteAuthorRecordById(file, id);
}
