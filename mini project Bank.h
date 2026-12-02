// Bank.h - Bank class: owns all accounts and handles every file operation
#ifndef BANK_H
#define BANK_H

#include "Account.h"
#include <string>
#include <vector>

class Bank {
private:
    std::vector<Account> accounts;
    std::string accountFile;       // accounts.dat      (read + rewrite)
    std::string logFile;           // transactions.log  (append + read)

    Account& findAccount(int accountNo);

public:
    Bank(const std::string& accFile, const std::string& txnFile);

    void loadAccounts();           // throws FileException / CorruptDataException
    void saveAccounts() const;     // throws FileException
    void createDefaultAccounts();

    Account& authenticate(int accountNo, int pin);
    void transfer(Account& from, int toAccountNo, double amount);

    void logTransaction(int accountNo, const std::string& type,
                        double amount, double balanceAfter) const;
    std::vector<std::string> getMiniStatement(int accountNo,
                                              std::size_t count = 5) const;

    static std::string todayDate();   // YYYYMMDD
    static std::string timeStamp();   // DD-MM-YYYY HH:MM:SS
};

#endif // BANK_H
