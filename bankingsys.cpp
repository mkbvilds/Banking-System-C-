#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <unordered_set>
#include <algorithm>



using namespace std;

class BankAccount {
protected:
    string name;
    string idNumber;
    string phoneNumber;
    string accountNumber;
    double balance;
    double loanAmount;
    vector<string> transactions;
    

public:
   BankAccount(const string& name, const string& id, const string& phone, const string& accNum)
        : name(name), idNumber(id), phoneNumber(phone), accountNumber(accNum), balance(0), loanAmount(0) {}
   

    virtual ~BankAccount() {}

   

    virtual void withdrawMoney(double amount) {
        if (balance >= amount) {
            balance -= amount;
            transactions.push_back("Withdraw: $" + to_string(amount));
        } else {
            cout << "Insufficient funds." << endl;
        }
    }

    virtual void depositMoney(double amount) {
        balance += amount;
        transactions.push_back("Deposit: $" + to_string(amount));
    }

    virtual void saveMoney(double amount) {
        balance += amount;
        transactions.push_back("Save: $" + to_string(amount));
    }

    virtual void requestLoan(double amount) {
        if (loanAmount > 0) {
            cout << "You already have an outstanding loan." << endl;
        } else {
            loanAmount = amount;
            balance += amount;
            transactions.push_back("Loan: $" + to_string(amount));
        }
    }

    virtual void transferMoney(BankAccount* destination, double amount) {
        if (balance >= amount) {
            balance -= amount;
            destination->balance += amount;
            transactions.push_back("Transfer: $" + to_string(amount) + " to account " + destination->accountNumber);
        } else {
            cout << "Insufficient funds." << endl;
        }
    }
   virtual void displayBankDetails() const {
    
        cout << "Name: " << name << endl;
        cout << "ID Number: " << idNumber << endl;
        cout << "Phone Number: " << phoneNumber << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: $" << balance << endl;
        cout << "Loan Amount: $" << loanAmount << endl;
        cout << "Press any key to continue..." << endl;
        cin.ignore(); // Wait for user input
    }

  void recordTransaction(const string& transactionType, double amount, const string& destinationAccount = "") {
    string transactionDetails;
    if (transactionType == "Withdraw" || transactionType == "Deposit") {
        transactionDetails = transactionType + ": $" + to_string(amount);
    } else if (transactionType == "Transfer") {
        if (!destinationAccount.empty()) {
            transactionDetails = transactionType + ": $" + to_string(amount) + " to account " + destinationAccount;
        } else {
            transactionDetails = transactionType + ": $" + to_string(amount) + " (Received)";
        }
    }
    transactions.push_back(transactionDetails);
}

virtual void viewTransactionHistory() const {
    system("clear");
    cout << "Transaction History:" << endl;
    for (const auto& transaction : transactions) {
        cout <<  transaction << endl;
    }
    cout << "\t\t\t\t\tPress any key to continue..." << endl;
    cin.ignore(); 
}


    virtual void saveUserInfoToFile() const {
        ofstream userInfoFile(accountNumber + "_user_info.txt");
        userInfoFile << "Name: " << name << endl;
        userInfoFile << "ID Number: " << idNumber << endl;
        userInfoFile << "Phone Number: " << phoneNumber << endl;
        userInfoFile << "Balance: $" << balance << endl;
        userInfoFile << "Loan Amount: $" << loanAmount << endl;
        for (const auto& transaction : transactions) {
            userInfoFile << transaction << endl;
        }
        userInfoFile.close();
    }

    void setAccountNumber(const string& accNum) {
        accountNumber = accNum;
    }

    string getAccountNumber() const {
        return accountNumber;
    }

    string getName() const {
        return name;
    }
    string getIDNumber() const {
    return idNumber;
}

string getPhoneNumber() const {
    return phoneNumber;
}

double getBalance() const {
    return balance;
}

double getLoanAmount() const {
    return loanAmount;
}
};



BankAccount* createAccount(vector<BankAccount*>& accounts, unordered_set<string>& usedAccountNumbers) {
    system("clear");
    string name, idNumber, phoneNumber;
    int pin;
    cout<< "\t\t\t\t\tPLEASE FILL IN THE FOLLOWING FIELDS TO CREATE YOUR ACCOUNT\n\n\n"<<endl;

    cout << "\t\t\t\t\t\t\tEnter your name: ";
    cin >> name;
    cout << "\t\t\t\t\t\t\tEnter your ID number: ";
    cin >> idNumber;
    cout << "\t\t\t\t\t\t\tEnter your phone number: ";
    cin >> phoneNumber;
    cout << "\t\t\t\t\t\t\tEnter your PIN: ";
    cin >> pin;

    char accountType;
    cout << "\t\t\t\t\t\tChoose account type (C for Checking, S for Savings): ";
    cin >> accountType;

    BankAccount* newAccount = nullptr;
    string accountNumber;
    do {
        accountNumber = "ACC";
        for (int i = 0; i < 13; ++i) {
            accountNumber += to_string(rand() % 10);
        }
    } while (usedAccountNumbers.count(accountNumber) > 0);

    
    newAccount = new BankAccount(name, idNumber, phoneNumber, accountNumber);

    usedAccountNumbers.insert(accountNumber);
    accounts.push_back(newAccount);

    cout << "Account created successfully! Your account number is: " << accountNumber << endl;
    return newAccount;
}
BankAccount* login(const vector<BankAccount*>& accounts) {
    system("clear");
    string accountNumber;
    int pin;
    cout << "Enter your account number: ";
    cin >> accountNumber;
    cout << "Enter your PIN: ";
    cin >> pin;
system("cls");
    for (auto account : accounts) {
        
        if (account->getAccountNumber() == accountNumber) { 
            cout << "Login successful!" << endl;
            return account;
        }
    }
 system("cls");
    cout << "Invalid account number or PIN. Login failed." << endl;
   
    return nullptr;
    
}



void saveAccountData(const vector<BankAccount*>& accounts) {
    for (const auto& account : accounts) {
        account->saveUserInfoToFile();
       
    }
}void performBankingOperations(BankAccount* account, vector<BankAccount*>& accounts) {
    int choice;
    double amount;
    string destinationAccountNumber;
    BankAccount* destinationAccount = nullptr;

    cout << "\t\t\t\t\t\t=====================================================================" << endl;
    cout << "                         \t\t\t\t\t\tWELCOME TO THE CITY BANK" << endl;
    cout << "\t\t\t\t\t\t=====================================================================" << endl;
    account->displayBankDetails();

    while (true) {
        
        cout << "\t\t\t\t\t\t\t1. Withdraw money" << endl;
        cout << "\t\t\t\t\t\t\t2. Deposit money" << endl;
        cout << "\t\t\t\t\t\t\t3. Save money" << endl;
        cout << "\t\t\t\t\t\t\t4. Request loan" << endl;
        cout << "\t\t\t\t\t\t\t5. Transfer money" << endl;
        cout << "\t\t\t\t\t\t\t6. View account details" << endl;
        cout << "\t\t\t\t\t\t\t7. View transaction history" << endl;
        cout << "\t\t\t\t\t\t\t8. Logout" << endl;
        cout << "\t\t\t\t\t\tEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter the amount to withdraw: $";
                cin >> amount;
                account->withdrawMoney(amount);
                system("cls");
                break;
            case 2:
                cout << "Enter the amount to deposit: $";
                cin >> amount;
                account->depositMoney(amount);
                system("clear");
                break;
            case 3:
                cout << "Enter the amount to save: $";
                cin >> amount;
                account->saveMoney(amount);
                system("clear");
                break;
            case 4:
                cout << "Enter the loan amount: $";
                cin >> amount;
                account->requestLoan(amount);
                system("clear");
                break;
            case 5:
                cout << "Enter the destination account number: ";
                cin >> destinationAccountNumber;
                destinationAccount = nullptr;
                for (auto acc : accounts) {
                    if (acc->getAccountNumber() == destinationAccountNumber) {
                        destinationAccount = acc;
                        break;
                    }
                }
                if (destinationAccount != nullptr) {
                    cout << "Enter the amount to transfer: $";
                    cin >> amount;
                    account->transferMoney(destinationAccount, amount);
                } else {
                    cout << "Destination account not found." << endl;
                }
                system("clear");
                break;
            case 6:
            system("clear");
                account->displayBankDetails();
                
                break;
            case 7:
            system("clear");
                account->viewTransactionHistory();
                break;
            case 8:
                cout << "Logging out..." << endl;
                account->saveUserInfoToFile();
                return;
            default:
                cout << "Invalid choice." << endl;
                break;
        }
    }
}


void mainDashboard() {
    vector<BankAccount*> accounts;
    unordered_set<string> usedAccountNumbers;
    BankAccount* loggedInAccount = nullptr;

    while (true) { // Infinite loop
        cout << "\t\t\t\t\t\t=====================================================================" <<endl;
        cout << "                         \t\t\t\t\t\tWELCOME TO THE CITY BANK" << endl;
        cout << "\t\t\t\t\t\t=====================================================================" <<endl;
        cout << "\t\t\t\t\t\t\t1. Create an account" << endl;
        cout << "\t\t\t\t\t\t\t2. Log in" << endl;
        cout << "\t\t\t\t\t\t\t3. Exit" << endl;
        cout << "\t\t\t\t\t\tEnter your choice: ";
        int choice;
        cin >> choice;

        switch (choice) {
        case 1: {
            BankAccount* createdAccount = createAccount(accounts, usedAccountNumbers);
            if (createdAccount != nullptr) {
                system("cls");
                cout << "\t\t\t\t\t\t\tYou have successfully created an account. Your account number is: " << createdAccount->getAccountNumber() << endl;
                cout << "\t\t\t\t\t\t\tMake sure you note your account number before exit since it will be used for your account transactions"<<endl;
                cout << "\t\t\t\t\t\t\tPlease press exit to clear the account number." <<endl;
                cout << "\t\t\t\t\t\t\tHave you gotten your account number and want to continue ? (PRESS 1 TO CONTINUE AND 2 TO EXIT)" <<endl;
                int opt;
                cin >>opt;
                switch (opt){
                    case 1:
                        loggedInAccount = login(accounts);
                        break;
                    case 2:
                        continue; 
                }
            }
            break;
        }
        case 2:
            loggedInAccount = login(accounts);
            break;
        case 3:
            // Save account data before exiting
            saveAccountData(accounts);
            // Cleanup - deallocate memory
            for (auto account : accounts) {
                delete account;
            }
            return; // Exit the function and terminate the program
        default:
            cout << "Invalid choice. Please try again." << endl;
            break;
        }

        
        if (loggedInAccount != nullptr) {
            performBankingOperations(loggedInAccount, accounts);
            loggedInAccount = nullptr; 
            system("cls");
        }
    }
}

int main() {
    mainDashboard(); 

    return 0;
}
