#include<iostream>
using namespace std;





class BankAccount{
    public:
    //simdi methods siraliyorum
    BankAccount(string name, int accNum, double initialBalance, int pin, bool isItFrozen = true);
    double getBalance();
    void deposit(double amount);
    void withdraw (double amount);
    bool isAccountFrozen();
    void unFreezeAccount(int pin);
    void setBalance(double newBalance);
    private:
    string customerName();
    int accountNumber();
    double balance();
    int securityPin();
    bool isFrozen();
};

BankAccount:: BankAccount(string name, int accNum, double initialBalance, int pin, bool isItFrozen = true)
 :customerName(name), accountNumber(accNum), balance(initialBalance), securityPin(pin), isFrozen(isItFrozen)
{
    cout<<"SUCCESS! A new"<< BankAccount <<"object is created."<<endl;
}

double BankAccount::getBalance(double balance){
    return balance;
}
void BankAccount::deposit(double amount){
    if (isFrozen){
    cout<<"ERROR: Cannot deposit!"<<endl;
    }else{ 
    balance += amount;
    cout<<"SUCCESS! New balance value is" << balance << "." <<endl;
    }
}
void BankAccount::withdraw (double amount){
    if (isFrozen){
        cout<<"ERROR: Cannot withdraw!"<<endl;}
    
    else{
        balance = balance - amount
        cout<<"SUCCESS! New balance value is" << balance << "." <<endl;
    } 
    
}
bool BankAccount::isAccountFrozen(){
    return isFrozen;
}
void BankAccount::unFreezeAccount(int pin){
    if (BankAccount.securityPin == pin){
        BankAccount.isFrozen == false
        cout<<"SUCCESS! The account is activated!"<<endl;}
    
    else{
        cout<<"ERROR: Unfreezing is failed!"<<endl;}
}
void BankAccount::setBalance(double newBalance){
    balance = newBalance;
    cout<<"SUCCESS! New balance value is" << newBalance << "." <<endl;
    
}



class BankEmployee{
    public:
    //simdi methods siraliyorum 
    BankEmployee(string name, int id, string title);
    void accessAccount(BankAccount& acc);
    void requestUnfreeze(BankAccount& acc, int pin);
    private:
    string employeeName();
    int employeeID();
    string jobTitle();
};

BankEmployee::BankEmployee(string name, int id, string title)
        : employeeName(name), employeeID(id), jobTitle(title)
    {
        cout << "SUCCESS! A new" << BankEmployee <<" object is created." << endl;
    }

void accessAccount(BankAccount &acc){
        cout << "The balance of the account is: " << acc.getBalance() << endl;
        cout << "The account is frozen: " << acc.isAccountFrozen() << endl;
}

void BankEmployee::requestUnfreeze(BankAccount& acc, int pin) {
    acc.unFreezeAccount(pin);
}