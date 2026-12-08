#include <iostream>
#include <string>
using namespace std;

// Node Class
class Node
{
public:
    int bookID;
    string title;
    string author;
    Node* next;
};

// HashTable Class
class HashTable
{
private:
    static const int SIZE = 10;
    Node* table[SIZE];

public:
    // Constructor
    HashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            table[i] = NULL;
        }
    }

    // Hash Function
    int hashFunction(int id)
    {
        return id % SIZE;
    }

    // 1. Insertion Operation
    void insert(int id, string bookTitle, string bookAuthor)
    {
        int index = hashFunction(id);
        Node* newNode = new Node;
        newNode->bookID = id;
        newNode->title = bookTitle;
        newNode->author = bookAuthor;
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Inserted Book ID " << id << " (\"" << bookTitle << "\") at Index " << index << endl;
    }

    // 2. Searching Operation
    void search(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->bookID == id)
            {
                cout << "Book Found at Index " << index << " -> "
                     << "Book ID: " << temp->bookID
                     << ", Title: " << temp->title
                     << ", Author: " << temp->author << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Book with ID " << id << " not found!" << endl;
    }

    // 3. Updating Operation
    void update(int id, string newTitle, string newAuthor)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->bookID == id)
            {
                temp->title = newTitle;
                temp->author = newAuthor;
                cout << "Book ID " << id << " updated successfully!" << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Book with ID " << id << " not found for update!" << endl;
    }

    // 4. Deletion Operation
    void deleteRecord(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];
        Node* prev = NULL;

        while (temp != NULL && temp->bookID != id)
        {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL)
        {
            cout << "Book with ID " << id << " not found for deletion!" << endl;
            return;
        }

        if (prev == NULL)
        {
            table[index] = temp->next;
        }
        else
        {
            prev->next = temp->next;
        }

        delete temp;
        cout << "Book ID " << id << " removed from Index " << index << endl;
    }

    // Display Hash Table
    void display()
    {
        cout << "\n========== LIBRARY BOOK HASH TABLE ==========" << endl;
        for (int i = 0; i < SIZE; i++)
        {
            cout << i << " : ";
            Node* temp = table[i];
            while (temp != NULL)
            {
                cout << "[" << temp->bookID << " | " << temp->title << " | " << temp->author << "] -> ";
                temp = temp->next;
            }
            cout << "NULL" << endl;
        }
        cout << "=============================================\n" << endl;
    }
};

int main()
{
    HashTable library;

    // 1. Insertion
    cout << "--- Performing Insertion ---" << endl;
    library.insert(201, "Data Structures", "Weiss");
    library.insert(211, "Algorithms", "Cormen");
    library.insert(221, "C++ Primer", "Lippman");
    library.insert(202, "Operating Systems", "Silberschatz");
    library.insert(212, "Database Systems", "Elmasri");
    library.insert(222, "Computer Networks", "Tanenbaum");
    library.insert(203, "Artificial Intelligence", "Russell");
    library.display();

    // 2. Searching
    cout << "--- Performing Search ---" << endl;
    library.search(211);
    library.display();

    // 3. Updating
    cout << "--- Performing Update ---" << endl;
    library.update(212, "Modern Database Systems", "Ramez Elmasri");
    library.display();

    // 4. Deletion
    cout << "--- Performing Deletion ---" << endl;
    library.deleteRecord(221);
    library.display();

    return 0;
}
