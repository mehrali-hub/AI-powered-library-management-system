#include<iostream>
#include<fstream>
#include<string>
using namespace std;

const int MAXBooks= 100;
const int MAXstudent = 100;

string book_Title[MAXBooks];
string bookAuthor[MAXBooks];
int bookNumbers[MAXBooks];
bool bookAvailable[MAXBooks];
int total_Books = 0;

string studentNames[MAXstudent];
int borrowedBooks[MAXstudent]; 
int totalStudents = 0;

void  displayallbooks();
void addBook();
void deleteBook();
void updateBook();
void borrowBook();
void returnBook();
void registerStudent();
void saveData();
void loadData();
void searchBook();
void showMenu();

int main() {
    loadData();
    int choice;
    do {
        showMenu();
        cin >> choice;
        cin.ignore(); // To clear newline buffer

        switch (choice) {
            case 1: addBook(); break;
            case 2: deleteBook(); break;
            case 3: updateBook(); break;
            case 4: borrowBook(); break;
            case 5: returnBook(); break;
            case 6: registerStudent(); break;
            case 7: searchBook(); break;
            case 8: saveData(); break;
            case 9: displayallbooks();  break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}

void displayallbooks(){
	if(total_Books == 0){
		cout<<"No books available"<<endl;
		return;
	}
	else
	{
	int i=0;
	while(i<total_Books)
	{
		cout<<" ------- "<<" Book "<< i+1<<"------"<<endl;
	cout<<" Book Title:"<< book_Title[i]<<endl;
    cout << "Book author: "<< bookAuthor[i]<<endl;
    cout << "Book number: "<< bookNumbers[i]<<endl;
    i++ ;
    }
	}
}

void showMenu() {
    cout << "\n--- Library Management System Menu ---\n"<<endl;
    cout << "1. Add Book\n"<<endl;
    cout << "2. Delete Book\n"<<endl;
    cout << "3. Update Book\n"<<endl;
    cout << "4. Borrow Book\n"<<endl;
    cout << "5. Return Book\n"<<endl;
    cout << "6. Register Student\n"<<endl;
    cout << "7. Search Book\n"<<endl;
    cout << "8. Save Data\n"<<endl;
    cout << "9. Dsiplay all Books\n"<<endl;
    cout << "0. Exit\n"<<endl;
    cout << "Enter your choice: "<<endl;
}

void addBook() {
    if (total_Books >= MAXBooks) {
        cout << "Book limit reached!\n"<<endl;
        return;
    }
    cout << "-----Enter book title:----- "<<endl;
    getline(cin, book_Title[total_Books]);
    cout << "-----Enter author: -----"<<endl;
    getline(cin, bookAuthor[total_Books]);
    cout << "-----Enter book number: -----"<<endl;
    cin >> bookNumbers[total_Books];
    cin.ignore();
    bookAvailable[total_Books] = true;
    total_Books++;
    cout << "-----Book added.\n-----"<<endl;
}



void deleteBook() {
    int num;
    cout << "-----Enter book number to delete: -----"<<endl;
    cin >> num;
    cin.ignore();
    for (int i = 0 ;i< total_Books ;i++) 
	 {
        if (bookNumbers[i] == num) {
            for (int j = i; j < total_Books - 1; j++) 
			 {
                book_Title [j] = book_Title [j + 1];
                bookAuthor[j] = bookAuthor[j + 1];
                bookNumbers[j] = bookNumbers[j + 1];
                bookAvailable[j] = bookAvailable[j + 1];
            }
            total_Books--;
            cout << "----Book deleted.----\n"<<endl;
            return;
        }
    }
    cout << "----Book not found.----\n"<<endl;
}


void updateBook() {
    int num;
    cout << "Enter book number to update: "<<endl;
    cin >> num;
    cin.ignore();
    for (int i = 0; i < total_Books; i++) {
        if (bookNumbers[i] == num) {
            cout << "Enter new title: "<<endl;
            getline(cin, book_Title[i]);
            cout << "Enter new author: "<<endl;
            getline(cin, bookAuthor[i]);
            cout << "Book updated.\n"<<endl;
            return;
        }
    }
    cout << "Book not found.\n"<<endl;
}

void borrowBook() {
    int num;
    string student;
    cout << "Enter student name: ";
    getline(cin, student);
    cout << "Enter book number: ";
    cin >> num;
    cin.ignore();

    for (int i = 0; i < total_Books; i++) {
        if (bookNumbers[i] == num && bookAvailable[i]) {
            bookAvailable[i] = false;
            borrowedBooks[totalStudents] = num;
            studentNames[totalStudents] = student;
            totalStudents++;
            cout << "-------Book borrowed successfully.------\n"<<endl;
            return;
        }
    }
    cout << "----OOPS SORRY Book not available.----\n"<<endl;
}



void returnBook() {
    int num;
    cout << "  Enter book number to return: "<<endl;
    cin >> num;
    string name;
    cin.ignore();
    cout<<"  Enter name of student: "<<endl;
    getline(cin,name);
    cin.ignore();

    for (int i = 0; i < total_Books; i++) 
	{
        if (bookNumbers[i] == num && studentNames[i]==name&& !bookAvailable[i]) {
            bookAvailable[i] = true;
            cout << " Book returned."<<endl;
            return;
        }
    }
    cout << " Invalid book number.";
}

void registerStudent() {
    if (totalStudents >= MAXstudent) {
        cout << "Student limit reached!\n"<<endl;
        return;
    }
    cout << "Enter student name: ";
    getline(cin, studentNames[totalStudents]);
    borrowedBooks[totalStudents] = -1;
    totalStudents++;
    cout << "Student registered."<<endl;
}

void searchBook() {
    string search;
    cout << "\nEnter book title or author: "<<endl;
    getline(cin, search);
    bool found;
	found = false;
    for (int i=0 ; i<total_Books ;i++) 
	{
        if (book_Title[i] == search || bookAuthor[i] == search)
		 {
            cout << "  BOOK: " << book_Title[i] << " , AUTHOR NAME: " << bookAuthor[i];
            cout << "  , NUMBER COUNT: " << bookNumbers[i] << " , AVAILABILITY: " << (bookAvailable[i] ? "Yes" : "No") << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << " OOPS SORRY No matching books found."<<endl;
    }
}



void saveData() {
    ofstream fout("library_data.txt");
    fout << total_Books << "\n";
    for (int i=0 ;i < total_Books ;i++)
	{
        fout<<" "<<book_Title[i] <<"\n"<< bookAuthor[i] <<"\n";
		fout<< bookNumbers[i] <<"\n"<< bookAvailable[i] <<"\n";
    }
    fout << totalStudents << "\n";
    for (int i = 0; i < totalStudents; i++) 
	{
        fout << studentNames[i] << "\n";
		fout << borrowedBooks[i] << "\n";
    }
    fout.close();
    cout << "----Data saved Sucessfully----"<<endl;
}

void loadData() {
    ifstream fin("library_data.txt");
    if (!fin) return;

    fin >> total_Books;
    fin.ignore();
    for(int i = 0 ;i<total_Books ; i++) 
	{
        getline(fin, book_Title[i]);
        getline(fin, bookAuthor[i]);
        fin >> bookNumbers[i];
        fin >> bookAvailable[i];
        fin.ignore();
    }
    fin >> totalStudents;
    fin.ignore();
    for (int i = 0 ; i < totalStudents ; i++ ) 
	{
        getline(fin, studentNames[i]);
        fin >> borrowedBooks[i];
        fin.ignore();
    }
    fin.close();
}