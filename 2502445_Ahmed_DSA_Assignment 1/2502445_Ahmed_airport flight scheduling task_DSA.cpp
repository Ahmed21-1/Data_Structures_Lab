#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class Node {
public:
    int flightNumber;
    string destination;
    string departureTime;
    Node* left;
    Node* right;

    Node(int fNum, string dest, string depTime) {
        flightNumber = fNum;
        destination = dest;
        departureTime = depTime;
        left = 0;
        right = 0;
    }
};

class FlightBST {
private:
    Node* root;

    Node* insert(Node* node, int fNum, string dest, string depTime) {
        if (node == 0) {
            return new Node(fNum, dest, depTime);
        }
        if (fNum < node->flightNumber) {
            node->left = insert(node->left, fNum, dest, depTime);
        } else if (fNum > node->flightNumber) {
            node->right = insert(node->right, fNum, dest, depTime);
        } else {
            cout << "Duplicate Flight Number " << fNum << " ignored.\n";
        }
        return node;
    }

    Node* search(Node* node, int fNum) {
        if (node == 0 || node->flightNumber == fNum) {
            return node;
        }
        if (fNum < node->flightNumber) {
            return search(node->left, fNum);
        }
        return search(node->right, fNum);
    }

    Node* findMin(Node* node) {
        while (node && node->left != 0) {
            node = node->left;
        }
        return node;
    }

    Node* findMax(Node* node) {
        while (node && node->right != 0) {
            node = node->right;
        }
        return node;
    }

    Node* deleteNode(Node* node, int fNum) {
        if (node == 0) return node;

        if (fNum < node->flightNumber) {
            node->left = deleteNode(node->left, fNum);
        } else if (fNum > node->flightNumber) {
            node->right = deleteNode(node->right, fNum);
        } else {
            // Case 1: No child (Leaf node)
            if (node->left == 0 && node->right == 0) {
                delete node;
                return 0;
            }
            // Case 2: One child
            else if (node->left == 0) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == 0) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            // Case 3: Two children
            Node* temp = findMin(node->right);
            node->flightNumber = temp->flightNumber;
            node->destination = temp->destination;
            node->departureTime = temp->departureTime;
            node->right = deleteNode(node->right, temp->flightNumber);
        }
        return node;
    }

    void inOrder(Node* node) {
        if (node == 0) return;
        inOrder(node->left);
        cout << "Flight #" << node->flightNumber << " | To: " << node->destination << " | Time: " << node->departureTime << "\n";
        inOrder(node->right);
    }

    void preOrder(Node* node) {
        if (node == 0) return;
        cout << "Flight #" << node->flightNumber << " | To: " << node->destination << " | Time: " << node->departureTime << "\n";
        preOrder(node->left);
        preOrder(node->right);
    }

    void postOrder(Node* node) {
        if (node == 0) return;
        postOrder(node->left);
        postOrder(node->right);
        cout << "Flight #" << node->flightNumber << " | To: " << node->destination << " | Time: " << node->departureTime << "\n";
    }

    int countNodes(Node* node) {
        if (node == 0) return 0;
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    int height(Node* node) {
        if (node == 0) return -1; // Height in terms of edges (-1 for empty, 0 for single node)
        return 1 + max(height(node->left), height(node->right));
    }

    void printTreeStructure(Node* node, string indent, bool last) {
        if (node != 0) {
            cout << indent;
            if (last) {
                cout << "R----";
                indent += "     ";
            } else {
                cout << "L----";
                indent += "|    ";
            }
            cout << node->flightNumber << " (" << node->destination << ")\n";
            printTreeStructure(node->left, indent, false);
            printTreeStructure(node->right, indent, true);
        }
    }

public:
    FlightBST() { root = 0; }

    void insertFlight(int fNum, string dest, string depTime) {
        root = insert(root, fNum, dest, depTime);
    }

    void searchFlight(int fNum) {
        Node* res = search(root, fNum);
        if (res) {
            cout << "[FOUND] Flight #" << res->flightNumber << " -> Destination: " << res->destination << ", Departure: " << res->departureTime << "\n";
        } else {
            cout << "[NOT FOUND] Flight #" << fNum << " does not exist.\n";
        }
    }

    void removeFlight(int fNum) {
        cout << "Deleting Flight #" << fNum << "...\n";
        root = deleteNode(root, fNum);
    }

    void displayTraversals() {
        cout << "\n--- IN-ORDER TRAVERSAL ---\n";
        inOrder(root);
        cout << "\n--- PRE-ORDER TRAVERSAL ---\n";
        preOrder(root);
        cout << "\n--- POST-ORDER TRAVERSAL ---\n";
        postOrder(root);
    }

    void displayMinMax() {
        Node* minNode = findMin(root);
        Node* maxNode = findMax(root);
        if (minNode && maxNode) {
            cout << "\nMinimum Flight Number: " << minNode->flightNumber << " (" << minNode->destination << ")\n";
            cout << "Maximum Flight Number: " << maxNode->flightNumber << " (" << maxNode->destination << ")\n";
        }
    }

    void displayStats() {
        cout << "Total Flights in BST: " << countNodes(root) << "\n";
        cout << "Height of BST: " << height(root) << "\n";
    }

    void displayTree() {
        cout << "\n--- FINAL BST STRUCTURE ---\n";
        printTreeStructure(root, "", true);
    }
};

int main() {
    FlightBST airport;

    // Inserting 12 flight records
    airport.insertFlight(500, "London", "10:30 AM");
    airport.insertFlight(300, "Dubai", "11:45 AM");
    airport.insertFlight(700, "New York", "01:15 PM");
    airport.insertFlight(200, "Istanbul", "02:00 PM");
    airport.insertFlight(400, "Toronto", "03:30 PM");
    airport.insertFlight(600, "Tokyo", "04:45 PM");
    airport.insertFlight(800, "Paris", "06:00 PM");
    airport.insertFlight(150, "Doha", "07:15 PM");
    airport.insertFlight(250, "Riyadh", "08:30 PM");
    airport.insertFlight(350, "Beijing", "09:45 PM");
    airport.insertFlight(650, "Sydney", "11:00 PM");
    airport.insertFlight(850, "Frankfurt", "11:55 PM");

    airport.displayTraversals();
    airport.displayMinMax();
    airport.displayStats();

    cout << "\n--- SEARCH OPERATIONS ---\n";
    airport.searchFlight(400);
    airport.searchFlight(999);

    cout << "\n--- DELETION OPERATIONS (ALL 3 CASES) ---\n";
    airport.removeFlight(150); // Case 1: Leaf node
    airport.removeFlight(800); // Case 2: Node with one child (850)
    airport.removeFlight(300); // Case 3: Node with two children

    cout << "\n--- AFTER DELETIONS ---\n";
    airport.displayStats();
    airport.displayTree();

    return 0;
}
