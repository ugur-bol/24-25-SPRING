//  ** HOW TO COMPILE and EXECUTE? **
// Open the Terminal
// Make sure you're in the folder where "oop_24_25_exercise1.cpp" is located.
   // Use `cd` to navigate that folder if needed.
// To compile:
   // clang++ -std=c++23 -Wall -Wextra -o ex_1 oop_24_25_exercise1.cpp
// To execute:
   // ./ex_1

#include <iostream>
using std::string;
using std::cout;
using std::endl;

// ** BankAccount Class ** 
class BankAccount {
private:
    string customerName;
    int accountNumber;
    double balance;
    int securityPin;
    bool isFrozen;

public:
    // Constructor
    BankAccount(const string& name, int accNum, double initialBalance, int pin, bool isItFrozen = true)
        : customerName{ name },
        accountNumber{ accNum },
        balance{ initialBalance },
        securityPin{ pin },
        isFrozen{ isItFrozen } // default True
    {
    }

    // Getter Methods
    double getBalance() const;
    string getCustomerName() const;
    int getAccountNumber() const;

    // Account Operations
    void deposit(double amount);
    void withdraw(double amount);
    bool isAccountFrozen() const;
    void unFreezeAccount(int pin);
    void setBalance(double newBalance);
};

// ** BankEmployee Class ** 
class BankEmployee {
private:
    string employeeName;
    int employeeID;
    string jobTitle;
 
public:
    // Constructor
    BankEmployee(const string& name, int id, const string& title)
        : employeeName{ name },
        employeeID{ id },
        jobTitle{ title }
    {
    }

    void accessAccount(const BankAccount& acc) const;  // call-by-reference
    void requestUnfreeze(BankAccount& acc, int pin) const;
    void printEmployeeInfo() const;  //Bonus: To display employee info

};

// ALL METHOD IMPLEMENTATIONS

// ==========================================================================
// 1-) BankAccount Methods 
// ==========================================================================

// Getter Methods
double BankAccount::getBalance() const {
    return balance;
}

string BankAccount::getCustomerName() const {
    return customerName;
}

int BankAccount::getAccountNumber() const {
    return accountNumber;
}

// Deposit Method
void BankAccount::deposit(double amount) {
    if (amount <= 0) {
        cout << "ERROR: Deposit amount must be positive!" << endl;
        return;
    }
    if (!isFrozen) {
        balance += amount;
        cout << "SUCCESS! New balance value is $" << balance << endl;
    }
    else {
        cout << "ERROR: Cannot deposit! Account is frozen." << endl;
    }
}

// Withdraw Method
void BankAccount::withdraw(double amount) {
    if (amount <= 0) {
        cout << "ERROR: Withdrawal amount must be positive!" << endl;
        return;
    }
    if (!isFrozen && balance >= amount) {
        balance -= amount;
        cout << "SUCCESS! New balance value is $" << balance << endl;
    }
    else {
        cout << "ERROR: Cannot withdraw! Either insufficient balance or account is frozen." << endl;
    }
}

// Check if Account is Frozen
bool BankAccount::isAccountFrozen() const {
    return isFrozen;  // returns the value of isFrozen. True or False
}

// Unfreeze Account Method
void BankAccount::unFreezeAccount(int pin) {
    if (pin == securityPin) {
        isFrozen = false;
        cout << "SUCCESS! The account is activated!" << endl;
    }
    else {
        cout << "ERROR: Unfreezing failed! Incorrect pin." << endl;
    }
}

// Set Balance Method
void BankAccount::setBalance(double newBalance) {
    balance = newBalance;
    cout << "SUCCESS! New balance value is $" << balance << endl;
}

// ==========================================================================
// 2-) BankEmployee Methods 
// ==========================================================================

// Employee Views Customer Account Details
void BankEmployee::accessAccount(const BankAccount& acc) const {
    cout << "\nEmployee Accessing Account Details:\n";
    cout << "Customer Name: " << acc.getCustomerName() << endl;
    cout << "Account Number: " << acc.getAccountNumber() << endl;
    cout << "Balance: $" << acc.getBalance() << endl;
}

// Employee Requests to Unfreeze Account
void BankEmployee::requestUnfreeze(BankAccount& acc, int pin) const {
    acc.unFreezeAccount(pin);
}

// BONUS: You can display Employee Info
void BankEmployee::printEmployeeInfo() const {
    cout << "\nEmployee Name: " << employeeName << ", ID: " << employeeID
         << ", Title: " << jobTitle << endl;
}


// MAIN() METHOD
int main() {
    // Step 1: Creating a bank account (default isFrozen = true)
    BankAccount customerAccount1{ "Cedric Noctair", 123456, 500.0, 4321 };

    // Step 2: Attempt deposit and withdraw 
    customerAccount1.deposit(200);  // ERROR: (account is frozen)
    customerAccount1.withdraw(100); // ERROR: (account is frozen)

    // Step 3: Check if account is frozen
    cout << "Is account frozen? " << (customerAccount1.isAccountFrozen() ? "Yes" : "No") << endl;

    // Step 4: Attempt to unfreeze 
    customerAccount1.unFreezeAccount(1234); // ERROR: incorrect PIN

    // Step 5: Attempt to unfreeze again
    customerAccount1.unFreezeAccount(4321); // SUCCESS!! correct PIN

    // Step 6: Attempt direct balance modification
    // You can uncomment the following line to see that the balance variable is inaccessible.
    // customerAccount1.balance = 10000;   // ERROR: balance is inaccessible!

    // Step 7: Modify balance using setBalance()
    customerAccount1.setBalance(10000);

    // Step 8: Perform deposit and withdraw
    customerAccount1.deposit(500);  // SUCCESS!
    customerAccount1.withdraw(300); // SUCCESS!

    // Step 9: Create an employee
    BankEmployee employee1{ "Isabella Ferrera", 1001, "Manager" };

    // Step 10: Employee tries to access account details
    employee1.accessAccount(customerAccount1); // SUCCESS!

    // Step 11: Create a second bank account (default isFrozen = true)
    BankAccount customerAccount2{ "Enrique Valdes", 789012, 250.0, 5678 };

    // Step 12: Employee accesses second account details
    employee1.accessAccount(customerAccount2); // SUCCESS!

    // Step 13: Employee unfreezes the second account
    employee1.requestUnfreeze(customerAccount2, 5678); // SUCCESS!

    // Step 14: Employee accesses second account after unfreezing
    employee1.accessAccount(customerAccount2); // SUCCESS!

    // Bonus: Display employee info:
    employee1.printEmployeeInfo();

    return 0;
}