#include <iostream>
#include <string>
using namespace std;

struct Contact {
    string name;
    string phone;
    Contact* left;
    Contact* right;

    Contact(string n, string p) {
        name = n;
        phone = p;
        left = nullptr;
        right = nullptr;
    }
};

// Insert a contact
Contact* insert(Contact* root, string name, string phone) {
    if (root == nullptr) {
        return new Contact(name, phone);
    }

    if (name < root->name) {
        root->left = insert(root->left, name, phone);
    }
    else if (name > root->name) {
        root->right = insert(root->right, name, phone);
    }
    else {
        root->phone = phone;
        cout << "Contact updated successfully.\n";
    }

    return root;
}

// Search for a contact
Contact* search(Contact* root, string name) {
    if (root == nullptr || root->name == name) {
        return root;
    }

    if (name < root->name) {
        return search(root->left, name);
    }

    return search(root->right, name);
}

// Find the smallest node
Contact* findMin(Contact* root) {
    while (root != nullptr && root->left != nullptr) {
        root = root->left;
    }

    return root;
}

// Delete a contact
Contact* deleteContact(Contact* root, string name) {
    if (root == nullptr) {
        return nullptr;
    }

    if (name < root->name) {
        root->left = deleteContact(root->left, name);
    }
    else if (name > root->name) {
        root->right = deleteContact(root->right, name);
    }
    else {
        // Node has no left child
        if (root->left == nullptr) {
            Contact* temp = root->right;
            delete root;
            return temp;
        }

        // Node has no right child
        if (root->right == nullptr) {
            Contact* temp = root->left;
            delete root;
            return temp;
        }

        // Node has two children
        Contact* temp = findMin(root->right);

        root->name = temp->name;
        root->phone = temp->phone;

        root->right = deleteContact(root->right, temp->name);
    }

    return root;
}

// Display contacts alphabetically
void inorder(Contact* root) {
    if (root == nullptr) {
        return;
    }

    inorder(root->left);

    cout << "Name: " << root->name
         << " | Phone: " << root->phone << endl;

    inorder(root->right);
}

// Free memory
void freeTree(Contact* root) {
    if (root == nullptr) {
        return;
    }

    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Contact* root = nullptr;

    int choice;
    string name, phone;

    do {
        cout << "\n===== CONTACT DIRECTORY =====\n";
        cout << "1. Insert Contact\n";
        cout << "2. Search Contact\n";
        cout << "3. Delete Contact\n";
        cout << "4. Display Contacts Alphabetically\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:
                cout << "Enter name: ";
                getline(cin, name);

                cout << "Enter phone number: ";
                getline(cin, phone);

                root = insert(root, name, phone);

                cout << "Contact saved successfully.\n";
                break;

            case 2:
                cout << "Enter name to search: ";
                getline(cin, name);

                {
                    Contact* result = search(root, name);

                    if (result != nullptr) {
                        cout << "Contact Found!\n";
                        cout << "Name: " << result->name << endl;
                        cout << "Phone: " << result->phone << endl;
                    }
                    else {
                        cout << "Contact not found.\n";
                    }
                }
                break;

            case 3:
                cout << "Enter name to delete: ";
                getline(cin, name);

                if (search(root, name) != nullptr) {
                    root = deleteContact(root, name);
                    cout << "Contact deleted successfully.\n";
                }
                else {
                    cout << "Contact not found.\n";
                }
                break;

            case 4:
                cout << "\nContact List (Alphabetical Order)\n";
                inorder(root);
                break;

            case 0:
                cout << "Exiting Contact Directory.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    freeTree(root);

    return 0;
}
