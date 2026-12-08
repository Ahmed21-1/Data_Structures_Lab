#include <iostream>
#include <string>
using namespace std;

// Node Class
class Node
{
public:
    int empID;
    string empName;
    double salary;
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
    void insert(int id, string name, double empSalary)
    {
        int index = hashFunction(id);
        Node* newNode = new Node;
        newNode->empID = id;
        newNode->empName = name;
        newNode->salary = empSalary;
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Inserted Employee ID " << id << " (" << name << ") at Index " << index << endl;
    }

    // 2. Searching Operation
    void search(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->empID == id)
            {
                cout << "Employee Found at Index " << index << " -> "
                     << "ID: " << temp->empID
                     << ", Name: " << temp->empName
                     << ", Salary: " << temp->salary << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Employee with ID " << id << " not found!" << endl;
    }

    // 3. Updating Operation
    void update(int id, string newName, double newSalary)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->empID == id)
            {
                temp->empName = newName;
                temp->salary = newSalary;
                cout << "Employee ID " << id << " updated successfully!" << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Employee with ID " << id << " not found for update!" << endl;
    }

    // 4. Deletion Operation
    void deleteRecord(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];
        Node* prev = NULL;

        while (temp != NULL && temp->empID != id)
        {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL)
        {
            cout << "Employee with ID " << id << " not found for deletion!" << endl;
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
        cout << "Employee ID " << id << " deleted from Index " << index << endl;
    }

    // Display Hash Table
    void display()
    {
        cout << "\n========== EMPLOYEE RECORD HASH TABLE ==========" << endl;
        for (int i = 0; i < SIZE; i++)
        {
            cout << i << " : ";
            Node* temp = table[i];
            while (temp != NULL)
            {
                cout << "[" << temp->empID << " | " << temp->empName << " | Rs." << temp->salary << "] -> ";
                temp = temp->next;
            }
            cout << "NULL" << endl;
        }
        cout << "================================================\n" << endl;
    }
};

int main()
{
    HashTable company;

    // 1. Insertion
    cout << "--- Performing Insertion ---" << endl;
    company.insert(301, "Bilal", 85000);
    company.insert(311, "Zain", 92000);
    company.insert(321, "Hina", 78000);
    company.insert(302, "Tariq", 65000);
    company.insert(312, "Nadia", 88000);
    company.insert(322, "Kamran", 95000);
    company.display();

    // 2. Searching
    cout << "--- Performing Search ---" << endl;
    company.search(311);
    company.display();

    // 3. Updating
    cout << "--- Performing Update ---" << endl;
    company.update(302, "Tariq Mahmood", 75000);
    company.display();

    // 4. Deletion
    cout << "--- Performing Deletion ---" << endl;
    company.deleteRecord(321);
    company.display();

    return 0;
}
