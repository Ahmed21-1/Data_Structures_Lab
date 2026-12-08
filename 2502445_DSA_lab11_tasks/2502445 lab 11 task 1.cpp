#include <iostream>
#include <string>
using namespace std;

// Node Class
class Node
{
public:
    int studentID;
    string studentName;
    string department;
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
    void insert(int id, string name, string dept)
    {
        int index = hashFunction(id);
        Node* newNode = new Node;
        newNode->studentID = id;
        newNode->studentName = name;
        newNode->department = dept;
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Inserted Student ID " << id << " (" << name << ") at Index " << index << endl;
    }

    // 2. Searching Operation
    void search(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->studentID == id)
            {
                cout << "Student Found at Index " << index << " -> "
                     << "ID: " << temp->studentID
                     << ", Name: " << temp->studentName
                     << ", Department: " << temp->department << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Student with ID " << id << " not found!" << endl;
    }

    // 3. Updating Operation
    void update(int id, string newName, string newDept)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->studentID == id)
            {
                temp->studentName = newName;
                temp->department = newDept;
                cout << "Student ID " << id << " updated successfully!" << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Student with ID " << id << " not found for update!" << endl;
    }

    // 4. Deletion Operation
    void deleteRecord(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];
        Node* prev = NULL;

        while (temp != NULL && temp->studentID != id)
        {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL)
        {
            cout << "Student with ID " << id << " not found for deletion!" << endl;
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
        cout << "Student ID " << id << " deleted from Index " << index << endl;
    }

    // 5 & 6. Display Hash Table and Count Students at Each Index
    void display()
    {
        cout << "\n========== UNIVERSITY STUDENT HASH TABLE ==========" << endl;
        for (int i = 0; i < SIZE; i++)
        {
            int count = 0;
            cout << i << " : ";
            Node* temp = table[i];
            while (temp != NULL)
            {
                cout << "[" << temp->studentID << " | " << temp->studentName << " | " << temp->department << "] -> ";
                count++;
                temp = temp->next;
            }
            cout << "NULL  (Total Students: " << count << ")" << endl;
        }
        cout << "===================================================\n" << endl;
    }
};

int main()
{
    HashTable university;

    // Insertion
    university.insert(105, "Ali", "BSAI");
    university.insert(115, "Ahmed", "BSDS");
    university.insert(125, "Sara", "BSCS");
    university.insert(135, "Usman", "BSSE");
    university.insert(106, "Ayesha", "BSAI");
    university.insert(116, "Hamza", "BSDS");
    university.insert(126, "Fatima", "BSCS");
    university.display();

    // Searching
    cout << "--- Searching Student ---" << endl;
    university.search(125);
    university.search(199);

    // Updating
    cout << "\n--- Updating Student ---" << endl;
    university.update(115, "Ahmed Raza", "BSAI");
    university.display();

    // Deletion
    cout << "--- Deleting Student ---" << endl;
    university.deleteRecord(125);
    university.display();

    return 0;
}
