/*
 * +---------------------------------------------------------------------------+
 * ¦                         BANKING SYSTEM                                     ¦
 * ¦                    DSA with C++ - PR. 10                                   ¦
 * ¦                                                                            ¦
 * ¦  Demonstrates: Class & Object, Polymorphism, Inheritance, Encapsulation   ¦
 * +---------------------------------------------------------------------------+
 */

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

// ---------------------------------------------------------------------------
// BASE CLASS: BankAccount
// ---------------------------------------------------------------------------
class BankAccount {
private:
    // Encapsulation: Private attributes
    string accountNumber;
    string accountHolderName;
    double balance;

public:
    // Constructor
    BankAccount(string accNum, string holderName, double initialBalance = 0.0) 
        : accountNumber(accNum), accountHolderName(holderName), balance(initialBalance) {
        cout << "\n? Account created successfully for " << holderName << endl;
    }

    // Virtual destructor for proper cleanup in inheritance
    virtual ~BankAccount() {}

    // -------------------------------------------------------------------------
    // ACCESSOR METHODS (Getters) - Encapsulation
    // -------------------------------------------------------------------------
    string getAccountNumber() const {
        return accountNumber;
    }

    string getAccountHolderName() const {
        return accountHolderName;
    }

    double getBalance() const {
        return balance;
    }

    // -------------------------------------------------------------------------
    // MUTATOR METHODS (Setters) - Encapsulation with validation
    // -------------------------------------------------------------------------
    void setAccountHolderName(string name) {
        accountHolderName = name;
    }

protected:
    // Protected setter for balance - only accessible by derived classes
    void setBalance(double newBalance) {
        balance = newBalance;
    }

public:
    // -------------------------------------------------------------------------
    // TRANSACTION METHODS
    // -------------------------------------------------------------------------
    
    // Deposit method - adds funds to the account
    virtual bool deposit(double amount) {
        if (amount <= 0) {
            cout << "\n? Invalid deposit amount. Amount must be positive." << endl;
            return false;
        }
        balance += amount;
        cout << "\n? Successfully deposited ?" << fixed << setprecision(2) << amount << endl;
        cout << "  New Balance: ?" << balance << endl;
        return true;
    }

    // Withdraw method - withdraws funds from the account
    virtual bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "\n? Invalid withdrawal amount. Amount must be positive." << endl;
            return false;
        }
        if (amount > balance) {
            cout << "\n? Insufficient funds. Available balance: ?" << fixed << setprecision(2) << balance << endl;
            return false;
        }
        balance -= amount;
        cout << "\n? Successfully withdrawn ?" << fixed << setprecision(2) << amount << endl;
        cout << "  New Balance: ?" << balance << endl;
        return true;
    }

    // -------------------------------------------------------------------------
    // DISPLAY METHOD - Virtual for polymorphism
    // -------------------------------------------------------------------------
    virtual void displayAccountInfo() const {
        cout << "\n+------------------------------------------+" << endl;
        cout << "¦          ACCOUNT INFORMATION             ¦" << endl;
        cout << "¦------------------------------------------¦" << endl;
        cout << "¦ Account Number  : " << setw(21) << left << accountNumber << " ¦" << endl;
        cout << "¦ Holder Name     : " << setw(21) << left << accountHolderName << " ¦" << endl;
        cout << "¦ Current Balance : ?" << setw(20) << left << fixed << setprecision(2) << balance << "¦" << endl;
        cout << "¦ Account Type    : " << setw(21) << left << getAccountType() << "¦" << endl;
    }

    // Virtual method for polymorphism - returns account type
    virtual string getAccountType() const {
        return "Basic Account";
    }

    // Virtual method for calculating interest (to be overridden)
    virtual double calculateInterest() const {
        return 0.0;
    }
};


// ---------------------------------------------------------------------------
// DERIVED CLASS 1: SavingsAccount (Inherits from BankAccount)
// ---------------------------------------------------------------------------
class SavingsAccount : public BankAccount {
private:
    double interestRate; // Annual interest rate in percentage

public:
    // Constructor using initialization list
    SavingsAccount(string accNum, string holderName, double initialBalance = 0.0, double rate = 4.0)
        : BankAccount(accNum, holderName, initialBalance), interestRate(rate) {}

    // Accessor for interest rate
    double getInterestRate() const {
        return interestRate;
    }

    // Mutator for interest rate
    void setInterestRate(double rate) {
        if (rate >= 0 && rate <= 15) {
            interestRate = rate;
        } else {
            cout << "\n? Invalid interest rate. Must be between 0% and 15%." << endl;
        }
    }

    // Override: Calculate interest based on balance and interest rate
    double calculateInterest() const override {
        return (getBalance() * interestRate) / 100.0;
    }

    // Method to apply interest to the account
    void applyInterest() {
        double interest = calculateInterest();
        setBalance(getBalance() + interest);
        cout << "\n? Interest Applied!" << endl;
        cout << "  Interest Amount: ?" << fixed << setprecision(2) << interest << endl;
        cout << "  New Balance: ?" << getBalance() << endl;
    }

    // Override: Get account type for polymorphism
    string getAccountType() const override {
        return "Savings Account";
    }

    // Override: Display account info with interest rate
    void displayAccountInfo() const override {
        BankAccount::displayAccountInfo();
        cout << "¦ Interest Rate   : " << setw(19) << left << (to_string(interestRate) + "%") << " ¦" << endl;
        cout << "¦ Annual Interest : ?" << setw(19) << left << fixed << setprecision(2) << calculateInterest() << "¦" << endl;
        cout << "+------------------------------------------+" << endl;
    }
};


// ---------------------------------------------------------------------------
// DERIVED CLASS 2: CheckingAccount (Inherits from BankAccount)
// ---------------------------------------------------------------------------
class CheckingAccount : public BankAccount {
private:
    double overdraftLimit; // Maximum overdraft allowed

public:
    // Constructor
    CheckingAccount(string accNum, string holderName, double initialBalance = 0.0, double odLimit = 5000.0)
        : BankAccount(accNum, holderName, initialBalance), overdraftLimit(odLimit) {}

    // Accessor for overdraft limit
    double getOverdraftLimit() const {
        return overdraftLimit;
    }

    // Mutator for overdraft limit
    void setOverdraftLimit(double limit) {
        if (limit >= 0) {
            overdraftLimit = limit;
            cout << "\n? Overdraft limit updated to ?" << limit << endl;
        } else {
            cout << "\n? Invalid overdraft limit." << endl;
        }
    }

    // Method to check if withdrawal exceeds overdraft limit
    bool checkOverdraft(double amount) const {
        double effectiveBalance = getBalance() + overdraftLimit;
        if (amount > effectiveBalance) {
            cout << "\n? Warning: Withdrawal of ?" << amount << " exceeds overdraft limit!" << endl;
            cout << "  Available (Balance + Overdraft): ?" << effectiveBalance << endl;
            return true; // Exceeds limit
        }
        return false; // Within limit
    }

    // Override: Withdraw with overdraft facility
    bool withdraw(double amount) override {
        if (amount <= 0) {
            cout << "\n? Invalid withdrawal amount. Amount must be positive." << endl;
            return false;
        }
        
        if (checkOverdraft(amount)) {
            return false;
        }

        setBalance(getBalance() - amount);
        cout << "\n? Successfully withdrawn ?" << fixed << setprecision(2) << amount << endl;
        
        if (getBalance() < 0) {
            cout << "  ? Account is in overdraft!" << endl;
        }
        cout << "  Current Balance: ?" << getBalance() << endl;
        return true;
    }

    // Override: Get account type for polymorphism
    string getAccountType() const override {
        return "Checking Account";
    }

    // Override: Display account info with overdraft details
    void displayAccountInfo() const override {
        BankAccount::displayAccountInfo();
        cout << "¦ Overdraft Limit : ?" << setw(19) << left << fixed << setprecision(2) << overdraftLimit << "¦" << endl;
        cout << "¦ Available Credit: ?" << setw(19) << left << (getBalance() + overdraftLimit) << "¦" << endl;
        cout << "+------------------------------------------+" << endl;
    }
};


// ---------------------------------------------------------------------------
// DERIVED CLASS 3: FixedDepositAccount (Inherits from BankAccount)
// ---------------------------------------------------------------------------
class FixedDepositAccount : public BankAccount {
private:
    int term; // Duration in months
    double interestRate; // FD interest rate (usually higher than savings)

public:
    // Constructor
    FixedDepositAccount(string accNum, string holderName, double depositAmount, int durationMonths = 12)
        : BankAccount(accNum, holderName, depositAmount), term(durationMonths) {
        // Set interest rate based on term duration
        if (term <= 6) {
            interestRate = 5.5;
        } else if (term <= 12) {
            interestRate = 6.5;
        } else if (term <= 24) {
            interestRate = 7.0;
        } else {
            interestRate = 7.5;
        }
    }

    // Accessor for term
    int getTerm() const {
        return term;
    }

    // Accessor for interest rate
    double getInterestRate() const {
        return interestRate;
    }

    // Override: Calculate fixed deposit interest (compound interest formula)
    double calculateInterest() const override {
        // Simple Interest for FD: P * R * T / 100
        // Where T is in years
        double timeInYears = term / 12.0;
        return (getBalance() * interestRate * timeInYears) / 100.0;
    }

    // Calculate maturity amount
    double getMaturityAmount() const {
        return getBalance() + calculateInterest();
    }

    // Override: Withdraw - FD typically doesn't allow partial withdrawal
    bool withdraw(double amount) override {
        cout << "\n+------------------------------------------+" << endl;
        cout << "¦  ? FIXED DEPOSIT WITHDRAWAL WARNING      ¦" << endl;
        cout << "¦------------------------------------------¦" << endl;
        cout << "¦ Premature withdrawal from Fixed Deposit  ¦" << endl;
        cout << "¦ may incur penalty charges.               ¦" << endl;
        cout << "+------------------------------------------+" << endl;
        
        cout << "\nDo you want to proceed with breaking the FD? (y/n): ";
        char choice;
        cin >> choice;
        
        if (choice == 'y' || choice == 'Y') {
            // Apply 1% penalty for premature withdrawal
            double penalty = getBalance() * 0.01;
            double availableAmount = getBalance() - penalty;
            
            if (amount > availableAmount) {
                cout << "\n? Cannot withdraw more than available amount after penalty." << endl;
                cout << "  Available after penalty: ?" << availableAmount << endl;
                return false;
            }
            
            cout << "\n? FD broken. Penalty of ?" << penalty << " applied." << endl;
            setBalance(getBalance() - amount - penalty);
            return true;
        }
        
        cout << "\n? Withdrawal cancelled." << endl;
        return false;
    }

    // Override: Deposit - FD typically doesn't allow additional deposits
    bool deposit(double amount) override {
        cout << "\n? Cannot add funds to Fixed Deposit account." << endl;
        cout << "  Please open a new Fixed Deposit for additional investment." << endl;
        return false;
    }

    // Override: Get account type for polymorphism
    string getAccountType() const override {
        return "Fixed Deposit";
    }

    // Override: Display account info with FD details
    void displayAccountInfo() const override {
        BankAccount::displayAccountInfo();
        cout << "¦ Term Duration   : " << setw(17) << left << (to_string(term) + " months") << " ¦" << endl;
        cout << "¦ Interest Rate   : " << setw(19) << left << (to_string(interestRate) + "%") << " ¦" << endl;
        cout << "¦ Interest Earned : ?" << setw(19) << left << fixed << setprecision(2) << calculateInterest() << "¦" << endl;
        cout << "¦ Maturity Amount : ?" << setw(19) << left << getMaturityAmount() << "¦" << endl;
        cout << "+------------------------------------------+" << endl;
    }
};


// ---------------------------------------------------------------------------
// UTILITY FUNCTIONS
// ---------------------------------------------------------------------------

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void displayMainMenu() {
    cout << "\n+------------------------------------------+" << endl;
    cout << "¦       ?? BANKING SYSTEM - MAIN MENU       ¦" << endl;
    cout << "¦------------------------------------------¦" << endl;
    cout << "¦  1. Create New Account                   ¦" << endl;
    cout << "¦  2. Deposit Funds                        ¦" << endl;
    cout << "¦  3. Withdraw Funds                       ¦" << endl;
    cout << "¦  4. Check Balance                        ¦" << endl;
    cout << "¦  5. Display Account Info                 ¦" << endl;
    cout << "¦  6. Calculate Interest                   ¦" << endl;
    cout << "¦  7. View All Accounts                    ¦" << endl;
    cout << "¦  8. Demonstrate Polymorphism             ¦" << endl;
    cout << "¦  0. Exit                                 ¦" << endl;
    cout << "+------------------------------------------+" << endl;
    cout << "\n? Enter your choice: ";
}

void displayAccountTypeMenu() {
    cout << "\n+------------------------------------------+" << endl;
    cout << "¦         SELECT ACCOUNT TYPE              ¦" << endl;
    cout << "¦------------------------------------------¦" << endl;
    cout << "¦  1. Savings Account                      ¦" << endl;
    cout << "¦  2. Checking Account                     ¦" << endl;
    cout << "¦  3. Fixed Deposit Account                ¦" << endl;
    cout << "+------------------------------------------+" << endl;
    cout << "\n? Enter your choice: ";
}

string generateAccountNumber(int count) {
    return "ACC" + to_string(1000 + count);
}

BankAccount* findAccount(vector<BankAccount*>& accounts, const string& accNum) {
    for (auto& acc : accounts) {
        if (acc->getAccountNumber() == accNum) {
            return acc;
        }
    }
    return nullptr;
}

// ---------------------------------------------------------------------------
// POLYMORPHISM DEMONSTRATION
// ---------------------------------------------------------------------------
void demonstratePolymorphism(vector<BankAccount*>& accounts) {
    cout << "\n+------------------------------------------+" << endl;
    cout << "¦      POLYMORPHISM DEMONSTRATION          ¦" << endl;
    cout << "¦------------------------------------------¦" << endl;
    cout << "¦ Calling virtual methods through base     ¦" << endl;
    cout << "¦ class pointers (BankAccount*)            ¦" << endl;
    cout << "+------------------------------------------+" << endl;

    if (accounts.empty()) {
        cout << "\n? No accounts exist. Please create some accounts first." << endl;
        return;
    }

    cout << "\n---------------------------------------------" << endl;
    cout << " Iterating through all accounts using" << endl;
    cout << " base class pointer (BankAccount*)" << endl;
    cout << "---------------------------------------------" << endl;

    for (BankAccount* accPtr : accounts) {
        cout << "\n? Account: " << accPtr->getAccountNumber() << endl;
        cout << "  getAccountType() returns: " << accPtr->getAccountType() << endl;
        cout << "  calculateInterest() returns: ?" << fixed << setprecision(2) << accPtr->calculateInterest() << endl;
        cout << "  [Virtual function dispatch in action!]" << endl;
    }

    cout << "\n---------------------------------------------" << endl;
    cout << " ? Polymorphism successfully demonstrated!" << endl;
    cout << "   Each account type executed its own" << endl;
    cout << "   overridden version of the methods." << endl;
    cout << "---------------------------------------------" << endl;
}


// ---------------------------------------------------------------------------
// MAIN FUNCTION
// ---------------------------------------------------------------------------
int main() {
    vector<BankAccount*> accounts; // Store all accounts using base class pointer
    int accountCounter = 0;
    int choice;

    cout << "\n+--------------------------------------------------------------+" << endl;
    cout << "¦                                                              ¦" << endl;
    cout << "¦          ??  WELCOME TO THE BANKING SYSTEM  ??               ¦" << endl;
    cout << "¦                                                              ¦" << endl;
    cout << "¦      Demonstrating OOP Concepts in C++:                      ¦" << endl;
    cout << "¦      • Class & Object                                        ¦" << endl;
    cout << "¦      • Inheritance                                           ¦" << endl;
    cout << "¦      • Polymorphism                                          ¦" << endl;
    cout << "¦      • Encapsulation                                         ¦" << endl;
    cout << "¦                                                              ¦" << endl;
    cout << "+--------------------------------------------------------------+" << endl;

    do {
        displayMainMenu();
        cin >> choice;

        switch (choice) {
            case 1: { // Create New Account
                displayAccountTypeMenu();
                int accType;
                cin >> accType;
                clearInputBuffer();

                string name;
                double initialDeposit;

                cout << "\n? Enter Account Holder Name: ";
                getline(cin, name);
                cout << "? Enter Initial Deposit Amount: ?";
                cin >> initialDeposit;

                accountCounter++;
                string accNum = generateAccountNumber(accountCounter);

                switch (accType) {
                    case 1: { // Savings Account
                        double rate;
                        cout << "? Enter Interest Rate (default 4.0%): ";
                        cin >> rate;
                        accounts.push_back(new SavingsAccount(accNum, name, initialDeposit, rate));
                        break;
                    }
                    case 2: { // Checking Account
                        double odLimit;
                        cout << "? Enter Overdraft Limit (default ?5000): ?";
                        cin >> odLimit;
                        accounts.push_back(new CheckingAccount(accNum, name, initialDeposit, odLimit));
                        break;
                    }
                    case 3: { // Fixed Deposit
                        int term;
                        cout << "? Enter Term Duration (in months): ";
                        cin >> term;
                        accounts.push_back(new FixedDepositAccount(accNum, name, initialDeposit, term));
                        break;
                    }
                    default:
                        cout << "\n? Invalid account type." << endl;
                        accountCounter--;
                }
                break;
            }

            case 2: { // Deposit
                clearInputBuffer();
                cout << "\n? Enter Account Number: ";
                string accNum;
                getline(cin, accNum);
                
                BankAccount* acc = findAccount(accounts, accNum);
                if (acc) {
                    double amount;
                    cout << "? Enter Deposit Amount: ?";
                    cin >> amount;
                    acc->deposit(amount);
                } else {
                    cout << "\n? Account not found." << endl;
                }
                break;
            }

            case 3: { // Withdraw
                clearInputBuffer();
                cout << "\n? Enter Account Number: ";
                string accNum;
                getline(cin, accNum);
                
                BankAccount* acc = findAccount(accounts, accNum);
                if (acc) {
                    double amount;
                    cout << "? Enter Withdrawal Amount: ?";
                    cin >> amount;
                    acc->withdraw(amount);
                } else {
                    cout << "\n? Account not found." << endl;
                }
                break;
            }

            case 4: { // Check Balance
                clearInputBuffer();
                cout << "\n? Enter Account Number: ";
                string accNum;
                getline(cin, accNum);
                
                BankAccount* acc = findAccount(accounts, accNum);
                if (acc) {
                    cout << "\n+------------------------------------------+" << endl;
                    cout << "¦           BALANCE ENQUIRY                ¦" << endl;
                    cout << "¦------------------------------------------¦" << endl;
                    cout << "¦ Account: " << setw(30) << left << acc->getAccountNumber() << " ¦" << endl;
                    cout << "¦ Balance: ?" << setw(29) << left << fixed << setprecision(2) << acc->getBalance() << "¦" << endl;
                    cout << "+------------------------------------------+" << endl;
                } else {
                    cout << "\n? Account not found." << endl;
                }
                break;
            }

            case 5: { // Display Account Info
                clearInputBuffer();
                cout << "\n? Enter Account Number: ";
                string accNum;
                getline(cin, accNum);
                
                BankAccount* acc = findAccount(accounts, accNum);
                if (acc) {
                    acc->displayAccountInfo(); // Polymorphic call
                } else {
                    cout << "\n? Account not found." << endl;
                }
                break;
            }

            case 6: { // Calculate Interest
                clearInputBuffer();
                cout << "\n? Enter Account Number: ";
                string accNum;
                getline(cin, accNum);
                
                BankAccount* acc = findAccount(accounts, accNum);
                if (acc) {
                    double interest = acc->calculateInterest(); // Polymorphic call
                    cout << "\n+------------------------------------------+" << endl;
                    cout << "¦         INTEREST CALCULATION             ¦" << endl;
                    cout << "¦------------------------------------------¦" << endl;
                    cout << "¦ Account Type  : " << setw(24) << left << acc->getAccountType() << "¦" << endl;
                    cout << "¦ Interest Amt  : ?" << setw(22) << left << fixed << setprecision(2) << interest << "¦" << endl;
                    cout << "+------------------------------------------+" << endl;

                    // Apply interest for savings account
                    SavingsAccount* savingsAcc = dynamic_cast<SavingsAccount*>(acc);
                    if (savingsAcc) {
                        cout << "\nWould you like to apply interest to this account? (y/n): ";
                        char applyChoice;
                        cin >> applyChoice;
                        if (applyChoice == 'y' || applyChoice == 'Y') {
                            savingsAcc->applyInterest();
                        }
                    }
                } else {
                    cout << "\n? Account not found." << endl;
                }
                break;
            }

            case 7: { // View All Accounts
                if (accounts.empty()) {
                    cout << "\n? No accounts exist in the system." << endl;
                } else {
                    cout << "\n+--------------------------------------------------------------+" << endl;
                    cout << "¦                    ALL ACCOUNTS SUMMARY                       ¦" << endl;
                    cout << "+--------------------------------------------------------------+" << endl;
                    
                    for (BankAccount* acc : accounts) {
                        acc->displayAccountInfo(); // Polymorphic call
                    }
                }
                break;
            }

            case 8: { // Demonstrate Polymorphism
                demonstratePolymorphism(accounts);
                break;
            }

            case 0: { // Exit
                cout << "\n+------------------------------------------+" << endl;
                cout << "¦     Thank you for using our Banking      ¦" << endl;
                cout << "¦              System! ??                   ¦" << endl;
                cout << "¦          Have a great day!               ¦" << endl;
                cout << "+------------------------------------------+" << endl;
                break;
            }

            default:
                cout << "\n? Invalid choice. Please try again." << endl;
        }

    } while (choice != 0);

    // Clean up: Delete all dynamically allocated accounts
    for (BankAccount* acc : accounts) {
        delete acc;
    }
    accounts.clear();

    return 0;
}

