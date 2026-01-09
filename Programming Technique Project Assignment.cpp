// Programming Technique Project Assignment.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>  // File Operations Header

using namespace std;

const int NUM = 20;  // Maximum number of books

struct LibraryBook  // Structure Declaration
{
    int bookID;
    string bookTitle;
    string bookAuthor;
    bool availability;
};

LibraryBook Book[NUM] = {};  // Array Declaration
int bookCount = 0;

/* Function Prototype */

void inputBook();
void loadFromFile();
void displayBook();
void searchBook();
void borrowBook();
void returnBook();
void saveToFile();

int main()
{
    int choice;
	char confirm;

    loadFromFile();

    do
    {
		cout << setfill('=') << setw(40) << "=" << endl;
        cout << "\tLibrary Mangaement System\t" << endl;
		cout << setfill('=') << setw(40) << "=" << endl;
        cout << "1. Input Book Information" << endl;
        cout << "2. Display Book List" << endl;
        cout << "3. Search Book" << endl;
        cout << "4. Borrow Book" << endl;
        cout << "5. Return Book" << endl;
		cout << "6. Save to File" << endl;
        cout << "7. Exit" << endl;
        cout << setfill('=') << setw(40) << "=" << endl;
        cout << "Enter your choice (1-7): ";
        cin >> choice;

        /* Selection for Function Call */

        switch (choice)
        {
        case 1:
            inputBook();
            break;
        case 2:
            displayBook();
            break;
        case 3:
            searchBook();
            break;
        case 4:
            borrowBook();
            break;
        case 5:
            returnBook();
            break;
        case 6:
            saveToFile();
            break;
        case 7:
            cout << "Exiting the program." << endl;
            return 0;
            break;
        default:
            cout << "Invalid choice. Please pick 1 - 7." << endl;
        }

		cout << "\nWould you like to perform another action? (Y/N): ";
		cin >> confirm;
		cout << endl;

	} while (confirm == 'Y' || confirm == 'y');

    return 0;
}

/* Function Definition */

void inputBook()
{
    if (bookCount >= NUM)
    {
        cout << "Library is full. Cannot add more books.\n";
        return;
    }

    cout << "\n-------- Input Book Information --------\n";

    for (int i = 0; i < NUM; i++)
    {
        cout << "Enter Book " << i + 1 << " ID: ";
        cin >> Book[i].bookID;

		cin.ignore();   // ignore the space or new line character

        cout << "Enter Book " << i + 1 << " Title: ";
        getline(cin, Book[i].bookTitle);

        cout << "Enter Book " << i + 1 << " Author: ";
        getline(cin, Book[i].bookAuthor);

        Book[i].availability = true;

        bookCount++;

        cout << endl;
    }

    cout << "All books are successfully added to the system." << endl;
	cout << setfill('-') << setw(40) << "-" << endl;
}


void displayBook()
{
    if (bookCount == 0)
    {
        cout << "No books available. Please input the book first.\n";
        return;
    }

    cout << "\n--------- Book List ---------\n";

    for (int i = 0; i < bookCount; i++)
    {
        cout << "Book ID: " << Book[i].bookID << endl;

        cout << "Book Title: " << Book[i].bookTitle << endl;

        cout << "Book Author: " << Book[i].bookAuthor << endl;

        if (Book[i].availability == true)
            cout << "Availability: Available" << endl;
        else
            cout << "Availability: Not available" << endl;

        cout << endl;
    }
    return;
}

void searchBook()
{
    if (bookCount == 0)
    {
        cout << "No books available. Please input the book first.\n";
        return;
    }

    int searchBookID;

    cout << "\n--------- Search Book ---------\n";
    cout << "Enter Book ID to search: ";
    cin >> searchBookID;

    for (int i = 0; i < bookCount; i++)
    {
        if (searchBookID == Book[i].bookID)
        {
            cout << "Book ID: " << Book[i].bookID << endl;

            cout << "Title: " << Book[i].bookTitle << endl;

            cout << "Author: " << Book[i].bookAuthor << endl;

            if (Book[i].availability == true)
                cout << "Availability: Available" << endl;
            else
                cout << "Availability: Not available" << endl;

            return;
        }
    }

    cout << "Book not found, please enter a valid Book ID." << endl;
}

void borrowBook()
{
    if (bookCount == 0)
    {
        cout << "No books can be borrowed. Please input the book first.\n";
        return;
    }

    int borrowBookID;

    cout << "\n--------- Borrow Book ---------\n";
    cout << "Enter Book ID to borrow: ";
    cin >> borrowBookID;

    for (int i = 0; i < bookCount; i++)
    {
        if (borrowBookID == Book[i].bookID)
        {
            if (Book[i].availability == true)
            {
                Book[i].availability = false;
                cout << "Book borrowed successfully.\n";
            }
            else
            {
                cout << "Book is already borrowed.\n";
            }
            return;
        }
    }

    cout << "Invalid Book ID." << endl;
}

void returnBook()
{
    if (bookCount == 0)
    {
        cout << "No books can be returned. Please input the book first.\n";
        return;
    }

    int returnBookID;

    cout << "\n--------- Return Book ---------\n";
    cout << "Enter Book ID to return: ";
    cin >> returnBookID;

    for (int i = 0; i < bookCount; i++)
    {
        if (returnBookID == Book[i].bookID)
        {
            Book[i].availability = true;
            cout << "Book returned successfully.\n";
            return;
        }
    }

    cout << "Invalid Book ID." << endl;
}

void saveToFile()
{
    if (bookCount == 0)
    {
        cout << "No books available. Please input the book first.\n";
        return;
    }

    ofstream outFile("library.txt");

    for (int i = 0; i < bookCount; i++)
    {
        outFile << Book[i].bookID << "," << Book[i].bookTitle << "," << Book[i].bookAuthor << ",";

        if (Book[i].availability == true)
            outFile << "Available";
        else
            outFile << "Not Available";

		outFile << endl;
    }

    outFile.close();
    cout << "Data saved to file successfully!\n";
}

void loadFromFile()
{
    ifstream inFile("library.txt");
    string status;

    if (!inFile)
    {
        cout << "No existing file found. Starting with empty library.\n";
        return;
    }

    while (bookCount < NUM && inFile >> Book[bookCount].bookID)
    {
        inFile.ignore(); // clear the new line character

        getline(inFile, Book[bookCount].bookTitle, ',');

        getline(inFile, Book[bookCount].bookAuthor, ',');

        getline(inFile, status);

        if (status == "Available")
            Book[bookCount].availability = true;
        else
            Book[bookCount].availability = false;

        bookCount++;
    }

    inFile.close();
}
