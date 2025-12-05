/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>
#include <string>
#include <unordered_map>
#include <stack>
#include <fstream>
#include <sstream>  // <<-- Added for stringstream
#include <stdexcept>
using namespace std;

// ------------------------ TRANSACTION CLASS ------------------------
class Transaction {
public:
    string type;
    string category;
    string date;
    int amount;

    Transaction(string t = "", string c = "", string d = "", int a = 0) {
        type = t;
        category = c;
        date = d;
        amount = a;
    }

    void display() {
        cout << "\n  Type: " << type << endl;
        cout << "  Category: " << category << endl;
        cout << "  Date: " << date << endl;
        cout << "  Amount: " << amount << endl;
    }
};

// ------------------------ NODE STRUCT FOR LINKED LIST ------------------------
struct Node {
    Transaction data;
    Node* next;
};

// ------------------------ GLOBAL HEAD POINTER ------------------------
Node* head = nullptr;

// ------------------------ CATEGORY INDEX ------------------------
unordered_map<string, stack<Node*>> categoryIndex;

// ------------------------ RECENT TRANSACTIONS STACK ------------------------
stack<Node*> recentTransactions;

// ------------------------ FILE HANDLING ------------------------
void saveToFile() {
    ofstream fout("transactions.txt");
    if (!fout) throw runtime_error("Unable to open file for saving.");

    Node* current = head;
    while (current != nullptr) {
        fout << current->data.type << ","
             << current->data.category << ","
             << current->data.date << ","
             << current->data.amount << endl;
        current = current->next;
    }
    fout.close();
}

void loadFromFile() {
    ifstream fin("transactions.txt");
    if (!fin) return; // File missing → start empty

    string line;
    while (getline(fin, line)) {
        stringstream ss(line);  // <<-- Using stringstream to split
        string type, category, date, amountStr;

        getline(ss, type, ',');
        getline(ss, category, ',');
        getline(ss, date, ',');
        getline(ss, amountStr, ',');

        int amount = stoi(amountStr);

        // Create new node
        Node* newNode = new Node{Transaction(type, category, date, amount), nullptr};

        // Insert at end of linked list
        if (head == nullptr) head = newNode;
        else {
            Node* temp = head;
            while (temp->next != nullptr) temp = temp->next;
            temp->next = newNode;
        }

        // Update category index
        categoryIndex[category].push(newNode);

        // Push to recent transactions
        recentTransactions.push(newNode);
    }

    fin.close();
}

// ------------------------ VALIDATION FUNCTIONS ------------------------
string validateType() {
    string t;
    while (true) {
        cout << "Enter Type (Income/Expense): ";
        cin >> t;
        if (t == "Income" || t == "Expense") break;
        cout << "Invalid type! Please enter Income or Expense.\n";
    }
    return t;
}

string selectCategory() {
    int catChoice;
    string category;
    while (true) {
        cout << "Select Category:\n";
        cout << "1. Grocery\n2. Medical\n3. Educational\n4. Pay\n5. Interest\n";
        cout << "Enter your choice: ";
        cin >> catChoice;

        switch(catChoice) {
            case 1: category = "Grocery"; break;
            case 2: category = "Medical"; break;
            case 3: category = "Educational"; break;
            case 4: category = "Pay"; break;
            case 5: category = "Interest"; break;
            default: cout << "Invalid choice! Try again.\n"; continue;
        }
        break;
    }
    return category;
}

int validateAmount() {
    int amount;
    while (true) {
        cout << "Enter Amount (positive number): ";
        cin >> amount;
        if (amount > 0) break;
        cout << "Invalid amount! Must be positive.\n";
    }
    return amount;
}

Transaction getTransactionFromUser() {
    string type = validateType();
    string category = selectCategory();
    string date;
    cout << "Enter Date: ";
    cin.ignore();
    getline(cin, date);
    int amount = validateAmount();
    return Transaction(type, category, date, amount);
}

// ------------------------ LINKED LIST OPERATIONS ------------------------
void addTransaction(Node* newNode) {
    // Insert at end
    if (head == nullptr) head = newNode;
    else {
        Node* temp = head;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = newNode;
    }

    // Update category index
    categoryIndex[newNode->data.category].push(newNode);

    // Push to recent transactions
    recentTransactions.push(newNode);
}

void displayAllTransactions() {
    if (head == nullptr) {
        cout << "\nNo transactions to display.\n";
        return;
    }

    Node* temp = head;
    int idx = 1;
    while (temp != nullptr) {
        cout << "\nT" << idx++ << ":";
        temp->data.display();
        temp = temp->next;
    }
}

void searchByCategory(const string& cat) {
    if (categoryIndex.find(cat) == categoryIndex.end() || categoryIndex[cat].empty()) {
        cout << "\nNo transactions found in category: " << cat << "\n";
        return;
    }

    stack<Node*> tempStack = categoryIndex[cat];
    cout << "\nTransactions in category '" << cat << "':\n";
    int idx = 1;
    while (!tempStack.empty()) {
        Node* node = tempStack.top();
        tempStack.pop();
        cout << "\nT" << idx++ << ":";
        node->data.display();
    }
}

void displayRecentTransactions(int n) {
    if (recentTransactions.empty()) {
        cout << "\nNo recent transactions.\n";
        return;
    }

    stack<Node*> tempStack = recentTransactions;
    cout << "\nLast " << n << " transactions:\n";
    int count = 0;
    while (!tempStack.empty() && count < n) {
        Node* node = tempStack.top();
        tempStack.pop();
        cout << "\nTransaction " << ++count << ":";
        node->data.display();
    }
}

// ------------------------ MAIN ------------------------
int main() {
    try {
        loadFromFile();
        cout << "Transactions loaded successfully.\n";
    }
    catch (const runtime_error& e) {
        cout << "\nError loading file: " << e.what() << endl;
    }

    int choice;
    do {
        try {
            cout << "\n----- Transaction Menu -----\n";
            cout << "1. Add Transaction\n";
            cout << "2. Display All Transactions\n";
            cout << "3. Search Transaction by Category\n";
            cout << "4. Display Recent Transactions\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    Transaction t = getTransactionFromUser();
                    Node* newNode = new Node{t, nullptr};
                    addTransaction(newNode);
                    cout << "\nTransaction Added Successfully!\n";
                    break;
                }
                case 2:
                    displayAllTransactions();
                    break;
                case 3: {
                    cin.ignore();
                    string cat;
                    cout << "Enter category to search: ";
                    getline(cin, cat);
                    searchByCategory(cat);
                    break;
                }
                case 4: {
                    int n;
                    cout << "Enter number of recent transactions to display: ";
                    cin >> n;
                    displayRecentTransactions(n);
                    break;
                }
                case 5:
                    saveToFile();
                    cout << "\nTransactions saved. Exiting program...\n";
                    break;
                default:
                    cout << "Invalid choice! Try again.\n";
            }

        } catch (const runtime_error& e) {
            cout << "\nError: " << e.what() << "\nProgram continues.\n";
        }
    } while (choice != 5);

    return 0;
}
