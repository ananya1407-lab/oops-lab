// Account.h - Account class: all data members are private (encapsulation)
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

class Account {
private:
    int         accountNo;
    std::string holderName;
    int         pin;               // never exposed through a getter
    double      balance;
    bool        locked;
    int         failedAttempts;    // wrong PINs in the current run
    double      withdrawnToday;    // cash withdrawn on 'lastWithdrawDate'
    std::string lastWithdrawDate;  // format YYYYMMDD

    static constexpr double DAILY_LIMIT  = 20000.0;
    static constexpr int    MAX_ATTEMPTS = 3;

public:
    Account();
    Account(int no, const std::string& name, int pinCode, double openingBalance);

    // Read-only access (getters)
    int         getAccountNo()  const;
    std::string getHolderName() const;
    double      getBalance()    const;
    bool        isLocked()      const;

    // Operations that change state - each one validates before modifying
    void verifyPin(int enteredPin);
    void deposit(double amount);
    void withdraw(double amount, const std::string& today);
    void debit(double amount);     // used for transfers
    void credit(double amount);    // used for transfers
    void changePin(int oldPin, int newPin);

    // File handling support: one account <-> one text line
    std::string    toRecord() const;
    static Account fromRecord(const std::string& line);
};

#endif // ACCOUNT_H
