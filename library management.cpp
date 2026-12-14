
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

// Base Class
class Person
{
protected:
    string name;
    int id;

public:
    void getPersonDetails()
    {
        cout << "Enter Name: ";
        getline(cin >> ws, name);

        cout << "Enter ID: ";
        cin >> id;
    }

    void displayPerson()
    {
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
    }
};

// Derived Class
class Student : public Person
{
public:
    string course;

    void inputStudent()
    {
        getPersonDetails();

        cout << "Enter Course: ";
        getline(cin >> ws, course);
    }

    void displayStudent()
    {
        displayPerson();
        cout << "Course: " << course << endl;
    }
};

// Book Class
class Book
{
private:
    int bookID;
    string title;
    string author;
    bool issued;

public:

    Book()
    {
        bookID = 0;
        issued = false;
    }

    void addBook()
    {
        cout << "\nEnter Book ID: ";
        cin >> bookID;

        cout << "Enter Book Title: ";
        getline(cin >> ws, title);

        cout << "Enter Author Name: ";
        getline(cin >> ws, author);

        issued = false;
    }

    int getBookID()
    {
        return bookID;
    }

    bool isIssued()
    {
        return issued;
    }

    void issueBook()
    {
        issued = true;
    }

    void returnBook()
    {
        issued = false;
    }

    void displayBook()
    {
        cout << left << setw(10) << bookID
             << setw(25) << title
             << setw(20) << author
             << (issued ? "Issued" : "Available")
             << endl;
    }

    void saveBook(ofstream &file)
    {
        file << bookID << endl;
        file << title << endl;
        file << author << endl;
        file << issued << endl;
    }

    void loadBook(ifstream &file)
    {
        file >> bookID;
        file.ignore();

        getline(file, title);
        getline(file, author);

        file >> issued;
        file.ignore();
    }
};

// Library Class
class Library
{
private:
    vector<Book> books;

public:

    // Add Book
    void addNewBook()
    {
        Book b;

        cout << "\n===== ADD NEW BOOK =====\n";
        b.addBook();

        if (searchIndex(b.getBookID()) != -1)
        {
            cout << "Book ID already exists!\n";
            return;
        }

        books.push_back(b);
        saveData();

        cout << "Book Added Successfully!\n";
    }

    // Search Book
    int searchIndex(int id)
    {
        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getBookID() == id)
                return i;
        }

        return -1;
    }

    void searchBook()
    {
        int id;

        cout << "Enter Book ID: ";
        cin >> id;

        int index = searchIndex(id);

        if (index == -1)
        {
            cout << "Book Not Found!\n";
        }
        else
        {
            books[index].displayBook();
        }
    }

    // Display Books
    void displayBooks()
    {
        cout << "\n========== BOOK LIST ==========\n";

        if (books.empty())
        {
            cout << "No Books Available!\n";
            return;
        }

        cout << left << setw(10) << "Book ID"
             << setw(25) << "Title"
             << setw(20) << "Author"
             << "Status\n";

        for (int i = 0; i < books.size(); i++)
        {
            books[i].displayBook();
        }
    }

    // Issue Book
    void issueBook()
    {
        int id;

        cout << "Enter Book ID to Issue: ";
        cin >> id;

        int index = searchIndex(id);

        if (index == -1)
        {
            cout << "Book Not Found!\n";
        }
        else if (books[index].isIssued())
        {
            cout << "Book is Already Issued!\n";
        }
        else
        {
            books[index].issueBook();

            saveData();

            cout << "Book Issued Successfully!\n";
        }
    }

    // Return Book
    void returnBook()
    {
        int id;
        int lateDays;

        cout << "Enter Book ID: ";
        cin >> id;

        int index = searchIndex(id);

        if (index == -1)
        {
            cout << "Book Not Found!\n";
            return;
        }

        if (!books[index].isIssued())
        {
            cout << "This Book Was Not Issued!\n";
            return;
        }

        cout << "Enter Late Days (0 if on time): ";
        cin >> lateDays;

        if (lateDays < 0)
        {
            cout << "Invalid Number of Days!\n";
            return;
        }

        books[index].returnBook();

        int fine = lateDays * 5;

        cout << "Return Successful!\n";
        cout << "Total Fine: Rs. " << fine << endl;

        saveData();
    }

    // Delete Book
    void deleteBook()
    {
        int id;

        cout << "Enter Book ID to Delete: ";
        cin >> id;

        int index = searchIndex(id);

        if (index == -1)
        {
            cout << "Book Not Found!\n";
        }
        else if (books[index].isIssued())
        {
            cout << "Return the book before deleting!\n";
        }
        else
        {
            books.erase(books.begin() + index);

            saveData();

            cout << "Book Deleted Successfully!\n";
        }
    }

    // Save Data
    void saveData()
    {
        ofstream file("library.txt");

        file << books.size() << endl;

        for (int i = 0; i < books.size(); i++)
        {
            books[i].saveBook(file);
        }

        file.close();
    }

    // Load Data
    void loadData()
    {
        ifstream file("library.txt");

        if (!file)
            return;

        int count;
        file >> count;
        file.ignore();

        for (int i = 0; i < count; i++)
        {
            Book b;
            b.loadBook(file);
            books.push_back(b);
        }

        file.close();
    }
};

// Main Function
int main()
{
    Library lib;

    lib.loadData();

    int choice;

    do
    {
        cout << "\n=================================\n";
        cout << "      LIBRARY MANAGEMENT SYSTEM\n";
        cout << "=================================\n";

        cout << "1. Add New Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Delete Book\n";
        cout << "7. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                lib.addNewBook();
                break;

            case 2:
                lib.displayBooks();
                break;

            case 3:
                lib.searchBook();
                break;

            case 4:
                lib.issueBook();
                break;

            case 5:
                lib.returnBook();
                break;

            case 6:
                lib.deleteBook();
                break;

            case 7:
                cout << "Thank You!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
