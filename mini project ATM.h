// ATM.h - ATM class: user interface (menus, input validation, messages)
#ifndef ATM_H
#define ATM_H

#include "Bank.h"
#include <string>

class ATM {
private:
    Bank&    bank;
    Account* current;      // account of the logged-in user (nullptr if none)

    std::string readLine(const std::string& prompt) const;
    int         readInt(const std::string& prompt) const;
    double      readAmount(const std::string& prompt) const;

    void login();
    void sessionMenu();
    void showBalance() const;
    void doDeposit();
    void doWithdraw();
    void doTransfer();
    void showMiniStatement() const;
    void doChangePin();
    void commit(const std::string& type, double amount);

public:
    explicit ATM(Bank& b);
    void run();
};

#endif // ATM_H
