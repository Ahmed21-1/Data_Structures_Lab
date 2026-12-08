#include <iostream>
#include <string>
using namespace std;

// Node Class
class Node
{
public:
    int patientID;
    string patientName;
    int age;
    string assignedDoctor;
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
    void insert(int id, string name, int patientAge, string doctor)
    {
        int index = hashFunction(id);
        Node* newNode = new Node;
        newNode->patientID = id;
        newNode->patientName = name;
        newNode->age = patientAge;
        newNode->assignedDoctor = doctor;
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Inserted Patient ID " << id << " (" << name << ") at Index " << index << endl;
    }

    // 2. Searching Operation
    void search(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->patientID == id)
            {
                cout << "Patient Found at Index " << index << " -> "
                     << "ID: " << temp->patientID
                     << ", Name: " << temp->patientName
                     << ", Age: " << temp->age
                     << ", Doctor: " << temp->assignedDoctor << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Patient with ID " << id << " not found!" << endl;
    }

    // 3. Updating Operation
    void update(int id, string newName, int newAge, string newDoctor)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while (temp != NULL)
        {
            if (temp->patientID == id)
            {
                temp->patientName = newName;
                temp->age = newAge;
                temp->assignedDoctor = newDoctor;
                cout << "Patient ID " << id << " updated successfully!" << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Patient with ID " << id << " not found for update!" << endl;
    }

    // 4. Deletion Operation
    void deleteRecord(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];
        Node* prev = NULL;

        while (temp != NULL && temp->patientID != id)
        {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL)
        {
            cout << "Patient with ID " << id << " not found for deletion!" << endl;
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
        cout << "Patient ID " << id << " deleted from Index " << index << endl;
    }

    // Display Hash Table
    void display()
    {
        cout << "\n========== HOSPITAL PATIENT HASH TABLE ==========" << endl;
        for (int i = 0; i < SIZE; i++)
        {
            cout << i << " : ";
            Node* temp = table[i];
            while (temp != NULL)
            {
                cout << "[" << temp->patientID << " | " << temp->patientName
                     << " | Age:" << temp->age << " | " << temp->assignedDoctor << "] -> ";
                temp = temp->next;
            }
            cout << "NULL" << endl;
        }
        cout << "=================================================\n" << endl;
    }
};

int main()
{
    HashTable hospital;

    // 1. Insertion
    cout << "--- Performing Insertion ---" << endl;
    hospital.insert(401, "Hassan", 32, "Dr. Imran");
    hospital.insert(411, "Sana", 27, "Dr. Ayesha");
    hospital.insert(421, "Umar", 45, "Dr. Kamran");
    hospital.insert(402, "Zara", 22, "Dr. Sara");
    hospital.insert(412, "Fahad", 50, "Dr. Imran");
    hospital.insert(422, "Mona", 38, "Dr. Ayesha");
    hospital.insert(403, "Adnan", 60, "Dr. Tariq");
    hospital.display();

    // 2. Searching
    cout << "--- Performing Search ---" << endl;
    hospital.search(412);
    hospital.display();

    // 3. Updating
    cout << "--- Performing Update ---" << endl;
    hospital.update(411, "Sana Malik", 28, "Dr. Sara");
    hospital.display();

    // 4. Deletion
    cout << "--- Performing Deletion ---" << endl;
    hospital.deleteRecord(401);
    hospital.display();

    return 0;
}
