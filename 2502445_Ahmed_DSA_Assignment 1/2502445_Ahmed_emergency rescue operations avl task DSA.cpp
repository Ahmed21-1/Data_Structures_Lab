#include <iostream>
#include <string>
#include <queue>
#include <algorithm>
using namespace std;

class Node {
public:
    int emergencyID;
    string location;
    int severityLevel; // e.g., 1 (Low) to 10 (Critical)
    Node* left;
    Node* right;
    int height;

    Node(int id, string loc, int sev) {
        emergencyID = id;
        location = loc;
        severityLevel = sev;
        left = 0;
        right = 0;
        height = 1;
    }
};

class EmergencyAVL {
private:
    Node* root;

    int getHeight(Node* node) {
        return (node == 0) ? 0 : node->height;
    }

    int getBalanceFactor(Node* node) {
        return (node == 0) ? 0 : getHeight(node->left) - getHeight(node->right);
    }

    // Right Rotation (LL Case)
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }

    // Left Rotation (RR Case)
    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }

    Node* insert(Node* node, int id, string loc, int sev) {
        if (node == 0) {
            return new Node(id, loc, sev);
        }

        if (id < node->emergencyID) {
            node->left = insert(node->left, id, loc, sev);
        } else if (id > node->emergencyID) {
            node->right = insert(node->right, id, loc, sev);
        } else {
            return node; // Duplicate IDs not allowed
        }

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int balance = getBalanceFactor(node);

        // Case 1: Left Left (LL)
        if (balance > 1 && id < node->left->emergencyID) {
            return rightRotate(node);
        }
        // Case 2: Right Right (RR)
        if (balance < -1 && id > node->right->emergencyID) {
            return leftRotate(node);
        }
        // Case 3: Left Right (LR)
        if (balance > 1 && id > node->left->emergencyID) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        // Case 4: Right Left (RL)
        if (balance < -1 && id < node->right->emergencyID) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    Node* minValueNode(Node* node) {
        Node* current = node;
        while (current->left != 0) {
            current = current->left;
        }
        return current;
    }

    Node* deleteNode(Node* root, int id) {
        if (root == 0) return root;

        if (id < root->emergencyID) {
            root->left = deleteNode(root->left, id);
        } else if (id > root->emergencyID) {
            root->right = deleteNode(root->right, id);
        } else {
            if ((root->left == 0) || (root->right == 0)) {
                Node* temp = root->left ? root->left : root->right;
                if (temp == 0) {
                    temp = root;
                    root = 0;
                } else {
                    *root = *temp;
                }
                delete temp;
            } else {
                Node* temp = minValueNode(root->right);
                root->emergencyID = temp->emergencyID;
                root->location = temp->location;
                root->severityLevel = temp->severityLevel;
                root->right = deleteNode(root->right, temp->emergencyID);
            }
        }

        if (root == 0) return root;

        root->height = 1 + max(getHeight(root->left), getHeight(root->right));
        int balance = getBalanceFactor(root);

        // LL Case
        if (balance > 1 && getBalanceFactor(root->left) >= 0) {
            return rightRotate(root);
        }
        // LR Case
        if (balance > 1 && getBalanceFactor(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }
        // RR Case
        if (balance < -1 && getBalanceFactor(root->right) <= 0) {
            return leftRotate(root);
        }
        // RL Case
        if (balance < -1 && getBalanceFactor(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    Node* search(Node* node, int id) {
        if (node == 0 || node->emergencyID == id) return node;
        if (id < node->emergencyID) return search(node->left, id);
        return search(node->right, id);
    }

    void inOrder(Node* node) {
        if (node == 0) return;
        inOrder(node->left);
        cout << "ID: " << node->emergencyID << " | Location: " << node->location
             << " | Severity: " << node->severityLevel << "/10 | Height: " << node->height
             << " | BF: " << getBalanceFactor(node) << "\n";
        inOrder(node->right);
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
            cout << "ID:" << node->emergencyID << " (Sev:" << node->severityLevel << ", BF:" << getBalanceFactor(node) << ")\n";
            printTreeStructure(node->left, indent, false);
            printTreeStructure(node->right, indent, true);
        }
    }

public:
    EmergencyAVL() { root = 0; }

    void addEmergency(int id, string loc, int sev) {
        root = insert(root, id, loc, sev);
    }

    void removeEmergency(int id) {
        cout << "Deleting Emergency ID " << id << "...\n";
        root = deleteNode(root, id);
    }

    void findEmergency(int id) {
        Node* res = search(root, id);
        if (res) {
            cout << "[FOUND] ID: " << res->emergencyID << " | Location: " << res->location << " | Severity: " << res->severityLevel << "\n";
        } else {
            cout << "[NOT FOUND] Emergency ID " << id << " does not exist.\n";
        }
    }

    void displayInOrder() {
        cout << "\n--- IN-ORDER TRAVERSAL (SORTED BY EMERGENCY ID) ---\n";
        inOrder(root);
    }

    void displayLevelOrder() {
        cout << "\n--- LEVEL-ORDER (BFS) TRAVERSAL ---\n";
        if (root == 0) return;
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();
            cout << "ID: " << curr->emergencyID << " (" << curr->location << ", Sev: " << curr->severityLevel << ")  ";
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
        cout << "\n";
    }

    void displayTree() {
        cout << "\n--- FINAL BALANCED AVL TREE STRUCTURE ---\n";
        printTreeStructure(root, "", true);
    }
};

int main() {
    EmergencyAVL rescueSystem;

    // Inserting 12 emergency records (triggers LL, RR, LR, RL rotations)
    rescueSystem.addEmergency(50, "Sector F-10", 8);
    rescueSystem.addEmergency(30, "Blue Area", 9);
    rescueSystem.addEmergency(70, "Saddar", 6);
    rescueSystem.addEmergency(20, "G-11 Markaz", 7);
    rescueSystem.addEmergency(10, "F-7 Jinnah Super", 10); // Triggers LL Rotation
    rescueSystem.addEmergency(80, "Bahria Town", 5);
    rescueSystem.addEmergency(90, "DHA Phase 2", 8);      // Triggers RR Rotation
    rescueSystem.addEmergency(40, "I-8 Markaz", 6);
    rescueSystem.addEmergency(35, "Faizabad", 9);         // Triggers LR Rotation
    rescueSystem.addEmergency(60, "Chaklala", 7);
    rescueSystem.addEmergency(65, "Rawal Road", 8);       // Triggers RL Rotation
    rescueSystem.addEmergency(25, "Satellite Town", 4);

    rescueSystem.displayInOrder();
    rescueSystem.displayLevelOrder();

    cout << "\n--- SEARCH OPERATION ---\n";
    rescueSystem.findEmergency(35);
    rescueSystem.findEmergency(100);

    cout << "\n--- DELETION & AUTO-BALANCING ---\n";
    rescueSystem.removeEmergency(10);
    rescueSystem.removeEmergency(70);

    rescueSystem.displayInOrder();
    rescueSystem.displayTree();

    return 0;
}
