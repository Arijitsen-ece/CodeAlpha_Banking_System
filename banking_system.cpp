#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

// ================= CUSTOMER =================
class Customer {
public:
    int id;
    string name;

    Customer(int id, string name) {
        this->id = id;
        this->name = name;
    }
};

// ================= ACCOUNT =================
class Account {
public:
    int accountNo;
    int customerId;
    double balance;

    Account(int acc, int cid, double bal) {
        accountNo = acc;
        customerId = cid;
        balance = bal;
    }
};

// ================= TRANSACTION =================
class Transaction {
public:
    int accountNo;
    string type;
    double amount;

    Transaction(int acc, string t, double amt) {
        accountNo = acc;
        type = t;
        amount = amt;
    }
};

// ================= HELPER FUNCTIONS =================
double getBalance(int accNo) {
    ifstream file("accounts.txt");
    int acc, cid;
    double bal;
    while (file >> acc >> cid >> bal) {
        if (acc == accNo) {
            file.close();
            return bal;
        }
    }
    file.close();
    return -1;
}

void updateBalance(int accNo, double newBalance) {
    ifstream in("accounts.txt");
    ofstream out("temp.txt");

    int acc, cid;
    double bal;

    while (in >> acc >> cid >> bal) {
        if (acc == accNo)
            out << acc << " " << cid << " " << newBalance << endl;
        else
            out << acc << " " << cid << " " << bal << endl;
    }

    in.close();
    out.close();
    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");
}

// ================= MAIN PROGRAM =================
int main() {
    int choice;
    int customerId = 1, accountNo = 1001;

    do {
        cout << "\n===== BANKING SYSTEM =====\n";
        cout << "1. Create Customer\n";
        cout << "2. Create Account\n";
        cout << "3. Deposit\n";
        cout << "4. Withdraw\n";
        cout << "5. Transfer\n";
        cout << "6. View Account Details\n";
        cout << "7. View Transactions\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        // -------- Create Customer --------
        if (choice == 1) {
            string name;
            cout << "Enter customer name: ";
            cin.ignore();
            getline(cin, name);

            ofstream file("customers.txt", ios::app);
            file << customerId << " " << name << endl;
            file.close();

            cout << "Customer created. ID = " << customerId << endl;
            customerId++;
        }

        // -------- Create Account --------
        else if (choice == 2) {
            int cid;
            cout << "Enter customer ID: ";
            cin >> cid;

            ofstream file("accounts.txt", ios::app);
            file << accountNo << " " << cid << " 0.0\n";
            file.close();

            cout << "Account created. Account No = " << accountNo << endl;
            accountNo++;
        }

        // -------- Deposit --------
        else if (choice == 3) {
            int acc;
            double amt;
            cout << "Account number: ";
            cin >> acc;
            cout << "Amount: ";
            cin >> amt;

            double bal = getBalance(acc);
            if (bal == -1) {
                cout << "Account not found!\n";
                continue;
            }

            updateBalance(acc, bal + amt);

            ofstream t("transactions.txt", ios::app);
            t << acc << " Deposit " << amt << endl;
            t.close();

            cout << "Deposit successful.\n";
        }

        // -------- Withdraw --------
        else if (choice == 4) {
            int acc;
            double amt;
            cout << "Account number: ";
            cin >> acc;
            cout << "Amount: ";
            cin >> amt;

            double bal = getBalance(acc);
            if (bal < amt || bal == -1) {
                cout << "Insufficient balance!\n";
                continue;
            }

            updateBalance(acc, bal - amt);

            ofstream t("transactions.txt", ios::app);
            t << acc << " Withdraw " << amt << endl;
            t.close();

            cout << "Withdrawal successful.\n";
        }

        // -------- Transfer --------
        else if (choice == 5) {
            int from, to;
            double amt;
            cout << "From account: ";
            cin >> from;
            cout << "To account: ";
            cin >> to;
            cout << "Amount: ";
            cin >> amt;

            double balFrom = getBalance(from);
            double balTo = getBalance(to);

            if (balFrom < amt || balFrom == -1 || balTo == -1) {
                cout << "Transfer failed.\n";
                continue;
            }

            updateBalance(from, balFrom - amt);
            updateBalance(to, balTo + amt);

            ofstream t("transactions.txt", ios::app);
            t << from << " TransferOut " << amt << endl;
            t << to << " TransferIn " << amt << endl;
            t.close();

            cout << "Transfer successful.\n";
        }

        // -------- View Account --------
        else if (choice == 6) {
            int acc;
            cout << "Enter account number: ";
            cin >> acc;

            double bal = getBalance(acc);
            if (bal == -1)
                cout << "Account not found!\n";
            else
                cout << "Current Balance: ₹" << fixed << setprecision(2) << bal << endl;
        }

        // -------- View Transactions --------
        else if (choice == 7) {
            int acc;
            cout << "Enter account number: ";
            cin >> acc;

            ifstream t("transactions.txt");
            int a;
            string type;
            double amt;

            cout << "\nTransactions:\n";
            while (t >> a >> type >> amt) {
                if (a == acc)
                    cout << type << " ₹" << amt << endl;
            }
            t.close();
        }

    } while (choice != 8);

    return 0;
}
