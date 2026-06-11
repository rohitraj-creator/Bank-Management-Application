#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <regex>
#include <ctime>
#include <limits>
#include <cstdlib>

using namespace std;

// ==========================================
//           GLOBAL UTILITY FUNCTIONS
// ==========================================

// Helper function to clear the screen based on OS
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Helper to pause execution until user presses Enter
void pressEnterToContinue() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

// Helper to get current Date and Time as a formatted string
string getCurrentDateTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buf[80];
    if (ltm) {
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", ltm);
        return string(buf);
    }
    return "N/A";
}

// Helper to draw a horizontal visual divider
void drawDivider(char ch = '=', int length = 75) {
    cout << string(length, ch) << "\n";
}

// Helper to draw a screen header
void drawHeader(const string& title) {
    clearScreen();
    drawDivider('*');
    int totalWidth = 75;
    int padding = (totalWidth - 2 - title.length()) / 2;
    cout << "*" << string(padding, ' ') << title << string(totalWidth - 2 - title.length() - padding, ' ') << "*\n";
    drawDivider('*');
    cout << "\n";
}

// Input validation: Check if a string consists entirely of digits
bool isNumber(const string& str) {
    if (str.empty()) return false;
    return all_of(str.begin(), str.end(), ::isdigit);
}

// Input validation: Enforce exactly 10-digit phone numbers
bool isValidPhone(const string& phone) {
    if (phone.length() != 10) return false;
    return isNumber(phone);
}

// Input validation: Standard regex match for email addresses
bool isValidEmail(const string& email) {
    const regex pattern(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    return regex_match(email, pattern);
}

// Input validation: Ensure gender options are valid
bool isValidGender(string gender) {
    transform(gender.begin(), gender.end(), gender.begin(), ::tolower);
    return (gender == "m" || gender == "f" || gender == "o" || 
            gender == "male" || gender == "female" || gender == "other");
}

// ==========================================
//          SAFE INPUT GATHERERS
// ==========================================

// Safely reads a string from user input (handling spaces)
string getStringInput(const string& prompt, bool allowEmpty = false) {
    string val;
    while (true) {
        cout << prompt;
        getline(cin, val);
        // Trim leading and trailing spaces if any
        if (!allowEmpty && val.empty()) {
            cout << "Input cannot be empty. Please enter a value.\n";
        } else {
            return val;
        }
    }
}

// Safely reads an integer in a given range
int getIntInput(const string& prompt, int minVal = 0, int maxVal = numeric_limits<int>::max()) {
    int val;
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        stringstream ss(input);
        if (ss >> val && ss.eof()) {
            if (val >= minVal && val <= maxVal) {
                return val;
            } else {
                cout << "Invalid range. Please enter an integer between " << minVal << " and " << maxVal << ".\n";
            }
        } else {
            cout << "Invalid format. Please enter a valid integer.\n";
        }
    }
}

// Safely reads a double in a given range
double getDoubleInput(const string& prompt, double minVal = 0.0) {
    double val;
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        stringstream ss(input);
        if (ss >> val && ss.eof()) {
            if (val >= minVal) {
                return val;
            } else {
                cout << "Value cannot be negative. Must be at least " << minVal << ".\n";
            }
        } else {
            cout << "Invalid format. Please enter a valid decimal number.\n";
        }
    }
}

// Phone validator input wrapper
string getPhoneInput(const string& prompt) {
    while (true) {
        string phone = getStringInput(prompt);
        if (isValidPhone(phone)) {
            return phone;
        }
        cout << "Invalid phone number! Must be exactly 10 digits containing only numbers.\n";
    }
}

// Email validator input wrapper
string getEmailInput(const string& prompt) {
    while (true) {
        string email = getStringInput(prompt);
        if (isValidEmail(email)) {
            return email;
        }
        cout << "Invalid email address format! Example: name@domain.com\n";
    }
}

// Gender validator input wrapper
string getGenderInput(const string& prompt) {
    while (true) {
        string gender = getStringInput(prompt);
        if (isValidGender(gender)) {
            if (gender == "m" || gender == "male" || gender == "M" || gender == "Male") return "Male";
            if (gender == "f" || gender == "female" || gender == "F" || gender == "Female") return "Female";
            return "Other";
        }
        cout << "Invalid gender! Please enter 'Male', 'Female', or 'Other' (M/F/O).\n";
    }
}

// Account Type validator input wrapper
string getAccountTypeInput(const string& prompt) {
    while (true) {
        string type = getStringInput(prompt);
        transform(type.begin(), type.end(), type.begin(), ::tolower);
        if (type == "savings" || type == "s") return "Savings";
        if (type == "current" || type == "c") return "Current";
        cout << "Invalid account type! Please enter 'Savings' or 'Current'.\n";
    }
}

// ==========================================
//             DATA STRUCTURES
// ==========================================

// Struct representing a single log in transaction history
struct Transaction {
    int accountNumber;
    string dateTime;
    string type;
    double amount;
    double balanceAfter;
};

// Class representing a customer's Bank Account
class BankAccount {
private:
    int accountNumber;
    string customerName;
    int age;
    string gender;
    string address;
    string phone;
    string email;
    string accountType;
    double balance;

public:
    // Constructors
    BankAccount() : accountNumber(0), age(0), balance(0.0) {}
    BankAccount(int accNo, string name, int a, string g, string addr, string ph, string em, string type, double bal)
        : accountNumber(accNo), customerName(name), age(a), gender(g), address(addr), phone(ph), email(em), accountType(type), balance(bal) {}

    // Getters
    int getAccountNumber() const { return accountNumber; }
    string getCustomerName() const { return customerName; }
    int getAge() const { return age; }
    string getGender() const { return gender; }
    string getAddress() const { return address; }
    string getPhone() const { return phone; }
    string getEmail() const { return email; }
    string getAccountType() const { return accountType; }
    double getBalance() const { return balance; }

    // Setters
    void setPhone(const string& ph) { phone = ph; }
    void setAddress(const string& addr) { address = addr; }
    void setEmail(const string& em) { email = em; }
    void setBalance(double bal) { balance = bal; }

    // Financial Operations
    void deposit(double amount) {
        balance += amount;
    }

    bool withdraw(double amount) {
        if (balance >= amount) {
            balance -= amount;
            return true;
        }
        return false;
    }

    // Convert object data to a pipe-separated string for file output
    string serialize() const {
        stringstream ss;
        ss << accountNumber << "|"
           << customerName << "|"
           << age << "|"
           << gender << "|"
           << address << "|"
           << phone << "|"
           << email << "|"
           << accountType << "|"
           << fixed << setprecision(2) << balance;
        return ss.str();
    }

    // Load object state from a pipe-separated string
    void deserialize(const string& line) {
        stringstream ss(line);
        string item;
        
        getline(ss, item, '|');
        accountNumber = stoi(item);
        
        getline(ss, customerName, '|');
        
        getline(ss, item, '|');
        age = stoi(item);
        
        getline(ss, gender, '|');
        
        getline(ss, address, '|');
        
        getline(ss, phone, '|');
        
        getline(ss, email, '|');
        
        getline(ss, accountType, '|');
        
        getline(ss, item, '|');
        balance = stod(item);
    }

    // Display formatted record details
    void displayDetails() const {
        cout << left << setw(20) << "Account Number:" << accountNumber << "\n";
        cout << left << setw(20) << "Customer Name:" << customerName << "\n";
        cout << left << setw(20) << "Age:" << age << "\n";
        cout << left << setw(20) << "Gender:" << gender << "\n";
        cout << left << setw(20) << "Address:" << address << "\n";
        cout << left << setw(20) << "Phone Number:" << phone << "\n";
        cout << left << setw(20) << "Email Address:" << email << "\n";
        cout << left << setw(20) << "Account Type:" << accountType << "\n";
        cout << left << setw(20) << "Current Balance:" << "$" << fixed << setprecision(2) << balance << "\n";
    }
};

// ==========================================
//          BANK SYSTEM CONTROLLER
// ==========================================
class BankSystem {
private:
    vector<BankAccount> accounts;
    const string accountsFile = "accounts.txt";
    const string transactionsFile = "transactions.txt";

    // Load accounts from persistence storage (accounts.txt)
    void loadAccounts() {
        accounts.clear();
        ifstream file(accountsFile);
        if (!file.is_open()) {
            return; // If database doesn't exist, start fresh
        }
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            BankAccount acc;
            try {
                acc.deserialize(line);
                accounts.push_back(acc);
            } catch (...) {
                // Skips any corrupted entries gracefully
            }
        }
        file.close();
    }

    // Save all accounts back to accounts.txt
    void saveAccounts() {
        ofstream file(accountsFile, ios::trunc);
        if (file.is_open()) {
            for (const auto& acc : accounts) {
                file << acc.serialize() << "\n";
            }
            file.close();
        } else {
            cout << "[ERROR] Could not open " << accountsFile << " for saving data!\n";
        }
    }

    // Append a transaction log entry into transactions.txt
    void logTransaction(int accNo, const string& type, double amount, double balAfter) {
        ofstream file(transactionsFile, ios::app);
        if (file.is_open()) {
            file << accNo << "|"
                 << getCurrentDateTime() << "|"
                 << type << "|"
                 << fixed << setprecision(2) << amount << "|"
                 << fixed << setprecision(2) << balAfter << "\n";
            file.close();
        }
    }

    // Helper to check if an account number already exists
    bool accountExists(int accNo) const {
        for (const auto& acc : accounts) {
            if (acc.getAccountNumber() == accNo) return true;
        }
        return false;
    }

    // Helper to generate next auto-assigned account number
    int getNextAccountNumber() const {
        int maxAcc = 10000;
        for (const auto& acc : accounts) {
            if (acc.getAccountNumber() > maxAcc) {
                maxAcc = acc.getAccountNumber();
            }
        }
        return maxAcc + 1;
    }

    // Helper to search account index by Account Number
    int findAccountIndex(int accNo) const {
        for (size_t i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accNo) {
                return i;
            }
        }
        return -1;
    }

    // Helper to read and print mini transaction statements
    void printMiniStatement(int accNo) const {
        ifstream file(transactionsFile);
        vector<Transaction> accTx;
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                if (line.empty()) continue;
                stringstream ss(line);
                string item;
                Transaction tx;
                try {
                    getline(ss, item, '|');
                    tx.accountNumber = stoi(item);
                    
                    getline(ss, tx.dateTime, '|');
                    getline(ss, tx.type, '|');
                    
                    getline(ss, item, '|');
                    tx.amount = stod(item);
                    
                    getline(ss, item, '|');
                    tx.balanceAfter = stod(item);
                    
                    if (tx.accountNumber == accNo) {
                        accTx.push_back(tx);
                    }
                } catch (...) {
                    // Ignore corrupted log lines
                }
            }
            file.close();
        }
        
        cout << "\n";
        drawDivider('-', 67);
        cout << "                 MINI TRANSACTION HISTORY (Last 5)              \n";
        drawDivider('-', 67);
        if (accTx.empty()) {
            cout << "No transaction logs found for this account.\n";
        } else {
            cout << left << setw(22) << "Date & Time" 
                 << left << setw(18) << "Transaction Type" 
                 << right << setw(12) << "Amount" 
                 << right << setw(15) << "New Balance" << "\n";
            drawDivider('-', 67);
            
            int start = 0;
            if (accTx.size() > 5) {
                start = accTx.size() - 5;
            }
            for (size_t i = start; i < accTx.size(); ++i) {
                cout << left << setw(22) << accTx[i].dateTime
                     << left << setw(18) << accTx[i].type
                     << right << setw(12) << "$" << fixed << setprecision(2) << accTx[i].amount
                     << right << setw(15) << "$" << fixed << setprecision(2) << accTx[i].balanceAfter << "\n";
            }
        }
        drawDivider('-', 67);
    }

public:
    BankSystem() {
        loadAccounts();
    }

    // 1. CREATE NEW ACCOUNT
    void createAccount() {
        drawHeader("CREATE NEW ACCOUNT");

        int accNo;
        int choice = getIntInput("Choose Account Number Generation:\n1. Auto-generate Account Number\n2. Enter Custom Account Number\nSelect choice (1-2): ", 1, 2);
        
        if (choice == 1) {
            accNo = getNextAccountNumber();
            cout << "Generated Account Number: " << accNo << "\n\n";
        } else {
            while (true) {
                accNo = getIntInput("Enter unique positive account number (e.g. 10001-99999): ", 1, 9999999);
                if (accountExists(accNo)) {
                    cout << "[ERROR] Account number " << accNo << " already exists! Try another one.\n";
                } else {
                    break;
                }
            }
        }

        string name = getStringInput("Enter Customer Full Name: ");
        int age = getIntInput("Enter Customer Age (18-120): ", 18, 120);
        string gender = getGenderInput("Enter Gender (Male/Female/Other): ");
        string address = getStringInput("Enter Residential Address: ");
        string phone = getPhoneInput("Enter 10-digit Phone Number: ");
        string email = getEmailInput("Enter Email Address: ");
        string accountType = getAccountTypeInput("Enter Account Type (Savings/Current): ");
        double initialDeposit = getDoubleInput("Enter Initial Deposit Amount: $", 0.00);

        BankAccount newAcc(accNo, name, age, gender, address, phone, email, accountType, initialDeposit);
        accounts.push_back(newAcc);
        saveAccounts();

        // Log transaction history
        logTransaction(accNo, "Initial Deposit", initialDeposit, initialDeposit);

        cout << "\n[SUCCESS] Account created successfully!\n";
        drawDivider('-', 40);
        newAcc.displayDetails();
        drawDivider('-', 40);
        pressEnterToContinue();
    }

    // 2. DEPOSIT MONEY
    void depositMoney() {
        drawHeader("DEPOSIT MONEY");
        int accNo = getIntInput("Enter Account Number: ");
        int index = findAccountIndex(accNo);

        if (index == -1) {
            cout << "\n[ERROR] Account not found in our records.\n";
        } else {
            cout << "\nAccount Holder: " << accounts[index].getCustomerName() << "\n";
            cout << "Current Balance: $" << fixed << setprecision(2) << accounts[index].getBalance() << "\n\n";

            double amount = getDoubleInput("Enter Deposit Amount: $", 0.01); // Safe non-zero positive
            accounts[index].deposit(amount);
            saveAccounts();

            logTransaction(accNo, "Deposit", amount, accounts[index].getBalance());

            cout << "\n[SUCCESS] $" << fixed << setprecision(2) << amount << " deposited successfully!\n";
            cout << "Updated Balance: $" << fixed << setprecision(2) << accounts[index].getBalance() << "\n";
        }
        pressEnterToContinue();
    }

    // 3. WITHDRAW MONEY
    void withdrawMoney() {
        drawHeader("WITHDRAW MONEY");
        int accNo = getIntInput("Enter Account Number: ");
        int index = findAccountIndex(accNo);

        if (index == -1) {
            cout << "\n[ERROR] Account not found in our records.\n";
        } else {
            cout << "\nAccount Holder: " << accounts[index].getCustomerName() << "\n";
            cout << "Current Balance: $" << fixed << setprecision(2) << accounts[index].getBalance() << "\n\n";

            double amount = getDoubleInput("Enter Withdrawal Amount: $", 0.01);
            if (accounts[index].withdraw(amount)) {
                saveAccounts();
                logTransaction(accNo, "Withdrawal", amount, accounts[index].getBalance());
                cout << "\n[SUCCESS] $" << fixed << setprecision(2) << amount << " withdrawn successfully!\n";
                cout << "Updated Balance: $" << fixed << setprecision(2) << accounts[index].getBalance() << "\n";
            } else {
                cout << "\n[ERROR] Insufficient balance! Transaction declined.\n";
            }
        }
        pressEnterToContinue();
    }

    // 4. BALANCE INQUIRY
    void balanceInquiry() const {
        drawHeader("BALANCE INQUIRY & MINI STATEMENT");
        int accNo = getIntInput("Enter Account Number: ");
        int index = findAccountIndex(accNo);

        if (index == -1) {
            cout << "\n[ERROR] Account not found in our records.\n";
        } else {
            cout << "\n";
            drawDivider('-', 45);
            accounts[index].displayDetails();
            drawDivider('-', 45);
            
            // Print last 5 transactions from log file
            printMiniStatement(accNo);
        }
        pressEnterToContinue();
    }

    // 5. DISPLAY ALL ACCOUNTS
    void displayAllAccounts() const {
        drawHeader("ALL REGISTERED ACCOUNTS");

        if (accounts.empty()) {
            cout << "No records found in accounts.txt. Please create an account first.\n";
        } else {
            drawDivider('-', 97);
            cout << "| " << left << setw(10) << "Acc No"
                 << "| " << left << setw(18) << "Name"
                 << "| " << left << setw(4)  << "Age"
                 << "| " << left << setw(8)  << "Gender"
                 << "| " << left << setw(12) << "Phone"
                 << "| " << left << setw(22) << "Email"
                 << "| " << left << setw(9)  << "Type"
                 << "| " << right << setw(11) << "Balance" << " |\n";
            drawDivider('-', 97);

            for (const auto& acc : accounts) {
                string name = acc.getCustomerName();
                if (name.length() > 18) name = name.substr(0, 15) + "..."; // Truncate to fit column
                
                string email = acc.getEmail();
                if (email.length() > 22) email = email.substr(0, 19) + "..."; // Truncate to fit column

                cout << "| " << left << setw(10) << acc.getAccountNumber()
                     << "| " << left << setw(18) << name
                     << "| " << left << setw(4)  << acc.getAge()
                     << "| " << left << setw(8)  << acc.getGender()
                     << "| " << left << setw(12) << acc.getPhone()
                     << "| " << left << setw(22) << email
                     << "| " << left << setw(9)  << acc.getAccountType()
                     << "| " << right << setw(11) << fixed << setprecision(2) << acc.getBalance() << " |\n";
            }
            drawDivider('-', 97);
            cout << "Total registered accounts: " << accounts.size() << "\n";
        }
        pressEnterToContinue();
    }

    // 6. SEARCH ACCOUNT
    void searchAccount() const {
        drawHeader("SEARCH ACCOUNT");
        int choice = getIntInput("Choose Search Option:\n1. Search by Account Number\n2. Search by Customer Name\nSelect choice (1-2): ", 1, 2);

        if (choice == 1) {
            int accNo = getIntInput("Enter Account Number to Search: ");
            int index = findAccountIndex(accNo);
            if (index == -1) {
                cout << "\n[ERROR] Account with number " << accNo << " not found.\n";
            } else {
                cout << "\n[RESULT] Account Details Found:\n";
                drawDivider('-', 45);
                accounts[index].displayDetails();
                drawDivider('-', 45);
            }
        } else {
            string searchName = getStringInput("Enter Customer Name (or part of it): ");
            // Case-insensitive substring match
            string searchLower = searchName;
            transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);

            vector<int> matchIndices;
            for (size_t i = 0; i < accounts.size(); ++i) {
                string currentName = accounts[i].getCustomerName();
                transform(currentName.begin(), currentName.end(), currentName.begin(), ::tolower);
                if (currentName.find(searchLower) != string::npos) {
                    matchIndices.push_back(i);
                }
            }

            if (matchIndices.empty()) {
                cout << "\n[ERROR] No accounts matched the name: \"" << searchName << "\"\n";
            } else {
                cout << "\n[RESULT] " << matchIndices.size() << " record(s) matched your search:\n";
                for (int idx : matchIndices) {
                    drawDivider('-', 45);
                    accounts[idx].displayDetails();
                }
                drawDivider('-', 45);
            }
        }
        pressEnterToContinue();
    }

    // 7. UPDATE CUSTOMER DETAILS
    void updateAccountDetails() {
        drawHeader("UPDATE CUSTOMER DETAILS");
        int accNo = getIntInput("Enter Account Number: ");
        int index = findAccountIndex(accNo);

        if (index == -1) {
            cout << "\n[ERROR] Account not found in our records.\n";
        } else {
            cout << "\n--- CURRENT ACCOUNT DETAILS ---\n";
            cout << "Holder Name: " << accounts[index].getCustomerName() << "\n";
            cout << "1. Phone Number: " << accounts[index].getPhone() << "\n";
            cout << "2. Address:      " << accounts[index].getAddress() << "\n";
            cout << "3. Email:        " << accounts[index].getEmail() << "\n";
            cout << "-------------------------------\n";

            int choice = getIntInput("Choose what to modify:\n1. Update Phone Number\n2. Update Address\n3. Update Email Address\n4. Update All Details\n5. Cancel Operation\nSelect Choice (1-5): ", 1, 5);

            if (choice == 5) {
                cout << "\nModification cancelled.\n";
            } else {
                if (choice == 1 || choice == 4) {
                    string newPhone = getPhoneInput("Enter New 10-digit Phone Number: ");
                    accounts[index].setPhone(newPhone);
                }
                if (choice == 2 || choice == 4) {
                    string newAddr = getStringInput("Enter New Address: ");
                    accounts[index].setAddress(newAddr);
                }
                if (choice == 3 || choice == 4) {
                    string newEmail = getEmailInput("Enter New Email Address: ");
                    accounts[index].setEmail(newEmail);
                }

                saveAccounts();
                logTransaction(accNo, "Details Updated", 0.00, accounts[index].getBalance());
                cout << "\n[SUCCESS] Account details updated and saved successfully!\n";
            }
        }
        pressEnterToContinue();
    }

    // 8. DELETE ACCOUNT
    void deleteAccount() {
        drawHeader("DELETE CUSTOMER ACCOUNT");
        int accNo = getIntInput("Enter Account Number to Delete: ");
        int index = findAccountIndex(accNo);

        if (index == -1) {
            cout << "\n[ERROR] Account not found in our records.\n";
        } else {
            cout << "\n[WARNING] You are attempting to delete the following account:\n";
            drawDivider('-', 45);
            accounts[index].displayDetails();
            drawDivider('-', 45);

            string confirm = getStringInput("Are you absolutely sure you want to permanently delete this account? (YES/NO): ");
            transform(confirm.begin(), confirm.end(), confirm.begin(), ::tolower);

            if (confirm == "yes" || confirm == "y") {
                // Log final transaction before removal
                logTransaction(accNo, "Account Closed", accounts[index].getBalance(), 0.00);

                // Erase account from vector
                accounts.erase(accounts.begin() + index);
                saveAccounts();

                cout << "\n[SUCCESS] Account " << accNo << " deleted permanently from system records.\n";
            } else {
                cout << "\nAccount deletion cancelled.\n";
            }
        }
        pressEnterToContinue();
    }
};

// ==========================================
//             MAIN LOOP PROGRAM
// ==========================================

// Display the Main Menu options
void displayMenu() {
    cout << "  1. Create New Account\n";
    cout << "  2. Deposit Money\n";
    cout << "  3. Withdraw Money\n";
    cout << "  4. Balance Inquiry (Includes Mini-Statement)\n";
    cout << "  5. Display All Accounts\n";
    cout << "  6. Search Account\n";
    cout << "  7. Update Customer Details\n";
    cout << "  8. Delete Account\n";
    cout << "  9. Exit Application\n";
    drawDivider('-', 50);
}

// Display beautiful welcoming banner
void displayWelcomeBanner() {
    clearScreen();
    cout << R"(
 ██████╗  █████╗ ███╗   ██╗██╗  ██╗    ███████╗██╗   ██╗███████╗████████╗███████╗███╗   ███╗
 ██╔══██╗██╔══██╗████╗  ██║██║ ██╔╝    ██╔════╝╚██╗ ██╔╝██╔════╝╚══██╔══╝██╔════╝████╗ ████║
 ██████╔╝███████║██╔██╗ ██║█████╔╝     ███████╗ ╚████╔╝ ███████╗   ██║   █████╗  ██╔████╔██║
 ██╔══██╗██╔══██║██║╚██╗██║██╔═██╗     ╚════██║  ╚██╔╝  ╚════██║   ██║   ██╔══╝  ██║╚██╔╝██║
 ██████╔╝██║  ██║██║ ╚████║██║  ██╗    ███████║   ██║   ███████║   ██║   ███████╗██║ ╚═╝ ██║
 ╚══════╝ ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝  ╚═╝    ╚══════╝   ╚═╝   ╚══════╝   ╚═╝   ╚══════╝╚═╝     ╚═╝
    )";
    cout << "\n";
    drawDivider('=', 95);
    cout << "                 BANK MANAGEMENT APPLICATION (OOP & FILE PERSISTENCE)                \n";
    drawDivider('=', 95);
    cout << "\n";
    pressEnterToContinue();
}

int main() {
    displayWelcomeBanner();
    BankSystem system;

    while (true) {
        clearScreen();
        cout << "\n";
        drawDivider('=', 50);
        cout << "                BANK SYSTEM MAIN MENU             \n";
        drawDivider('=', 50);
        displayMenu();

        int choice = getIntInput("Please enter your choice (1-9): ", 1, 9);

        switch (choice) {
            case 1:
                system.createAccount();
                break;
            case 2:
                system.depositMoney();
                break;
            case 3:
                system.withdrawMoney();
                break;
            case 4:
                system.balanceInquiry();
                break;
            case 5:
                system.displayAllAccounts();
                break;
            case 6:
                system.searchAccount();
                break;
            case 7:
                system.updateAccountDetails();
                break;
            case 8:
                system.deleteAccount();
                break;
            case 9: {
                string confirm = getStringInput("\nAre you sure you want to exit? (YES/NO): ");
                transform(confirm.begin(), confirm.end(), confirm.begin(), ::tolower);
                if (confirm == "yes" || confirm == "y") {
                    clearScreen();
                    cout << "\n\n";
                    drawDivider('=', 60);
                    cout << "   Thank you for using Bank Management System! Have a nice day.\n";
                    drawDivider('=', 60);
                    cout << "\n\n";
                    return 0;
                }
                break;
            }
            default:
                cout << "[ERROR] Invalid option entered.\n";
                pressEnterToContinue();
        }
    }
    return 0;
}
