#include <iostream>
#include <string>
#include <memory>

using namespace std;

class BankAccount {
private:
    double balance;
    string accountHolder;

protected:
    
    double getBalance() const { return balance; }
    void setBalance(double newBalance) { balance = newBalance; }

public:
    BankAccount(double initialBalance, const string& holder)
        : balance(initialBalance), accountHolder(holder) {
    }

   
    virtual ~BankAccount() = default;

    virtual void deposit(double amount);
    virtual bool withdraw(double amount);
    void viewBalance() const;
    virtual string getAccountType() const { return "Standard Account"; }
};

void BankAccount::deposit(double amount) {
    if (amount <= 0) {
        cout << "Invalid deposit amount. Must be positive." << endl;
        return;
    }
    setBalance(getBalance() + amount);
    cout << "Successfully deposited $" << amount << "." << endl;
}

bool BankAccount::withdraw(double amount) {
    if (amount <= 0) {
        cout << "Invalid withdrawal amount. Must be positive." << endl;
        return false;
    }
    if (getBalance() >= amount) {
        setBalance(getBalance() - amount);
        cout << "Successfully withdrew $" << amount << "." << endl;
        return true;
    }
    cout << "Insufficient funds. Withdrawal failed." << endl;
    return false;
}

void BankAccount::viewBalance() const {
    cout << "Your current balance is: $" << getBalance() << endl;
}


class SavingsAccount : public BankAccount {
private:
    double interestRate;
    double minimumBalance;

public:
    SavingsAccount(double initialBalance, const string& holder, double rate, double minBal)
        : BankAccount(initialBalance, holder), interestRate(rate), minimumBalance(minBal) {
    }

  
    void deposit(double amount) override {
        double interest = amount * interestRate;
        BankAccount::deposit(amount + interest);
        cout << "Added interest of $" << interest << " to your deposit." << endl;
    }

  
    bool withdraw(double amount) override {
        if (getBalance() - amount < minimumBalance) {
            cout << "Withdrawal denied. Balance would fall below minimum $" << minimumBalance << "." << endl;
            return false;
        }
        return BankAccount::withdraw(amount);
    }

    string getAccountType() const override { return "Savings Account"; }
};

int main() {
   
    cout << "Choose account type:\n1. Standard Account\n2. Savings Account\nChoice: ";
    int accType;
    cin >> accType;

    
    unique_ptr<BankAccount> account;
    if (accType == 2) {
        account = make_unique<SavingsAccount>(100.0, "User", 0.05, 50.0); 
    }
    else {
        account = make_unique<BankAccount>(100.0, "User");
    }

    cout << " Logged into: " << account->getAccountType() << endl;

    int choice;
    do {
        cout << " Bank System Menu "<<endl;
        cout << "1. View Balance" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Exit";
        cout << "Enter Choice: " << endl;
        cin >> choice;

        while (choice < 1 || choice > 4) {
            cout << "Invalid choice. Please enter 1-4: " << endl;
            cin >> choice;
        }

        switch (choice) {
        case 1:
            account->viewBalance();
            break;
        case 2: {
            double amount;
            cout << "Enter Deposit Amount: ";
            cin >> amount;
            account->deposit(amount);
            break;
        }
        case 3: {
            double amount;
            cout << "Enter Withdraw Amount: ";
            cin >> amount;
            account->withdraw(amount);
            break;
        }
        case 4:
            cout << "Exiting. Thank you!" << endl;
            break;
        }
    } while (choice != 4);

    return 0;
}