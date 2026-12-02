// Bank.cpp - Implementation of the Bank class (file handling lives here)
#include "Bank.h"
#include "Exceptions.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>

Bank::Bank(const std::string& accFile, const std::string& txnFile)
    : accountFile(accFile), logFile(txnFile) {}

Account& Bank::findAccount(int accountNo) {
    for (Account& a : accounts)
        if (a.getAccountNo() == accountNo) return a;
    throw AccountNotFoundException();
}

void Bank::loadAccounts() {
    std::ifstream in(accountFile);
    if (!in) throw FileException("Cannot open data file '" + accountFile + "'.");
    std::vector<Account> loaded;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        loaded.push_back(Account::fromRecord(line));   // may throw CorruptDataException
    }
    if (loaded.empty())
        throw CorruptDataException("Data file '" + accountFile + "' is empty.");
    accounts = loaded;
}

void Bank::saveAccounts() const {
    std::ofstream out(accountFile, std::ios::trunc);
    if (!out) throw FileException("Cannot write to data file '" + accountFile + "'.");
    for (const Account& a : accounts) out << a.toRecord() << '\n';
    if (!out) throw FileException("Error while writing '" + accountFile + "'.");
}

void Bank::createDefaultAccounts() {
    accounts.clear();
    accounts.push_back(Account(1001, "Ananya Manjunath",  1234, 25000.00));
    accounts.push_back(Account(1002, "Anshika Mukherjee", 4321, 15000.00));
    accounts.push_back(Account(1003, "Anusha R Hadimani", 2468,  5000.00));
}

Account& Bank::authenticate(int accountNo, int pin) {
    Account& acc = findAccount(accountNo);
    try {
        acc.verifyPin(pin);
    } catch (const AccountLockedException&) {
        saveAccounts();            // make the lock permanent in the file
        throw;                     // re-throw to the caller (ATM)
    }
    return acc;
}

void Bank::transfer(Account& from, int toAccountNo, double amount) {
    if (toAccountNo == from.getAccountNo())
        throw InvalidInputException("Cannot transfer to the same account.");
    Account& to = findAccount(toAccountNo);
    from.debit(amount);
    to.credit(amount);
    saveAccounts();
    logTransaction(from.getAccountNo(), "TRANSFER-OUT", amount, from.getBalance());
    logTransaction(to.getAccountNo(),   "TRANSFER-IN",  amount, to.getBalance());
}

void Bank::logTransaction(int accountNo, const std::string& type,
                          double amount, double balanceAfter) const {
    std::ofstream out(logFile, std::ios::app);
    if (!out) throw FileException("Cannot write to log file '" + logFile + "'.");
    out << accountNo << '|' << type << '|' << std::fixed << std::setprecision(2)
        << amount << '|' << balanceAfter << '|' << timeStamp() << '\n';
}

std::vector<std::string> Bank::getMiniStatement(int accountNo,
                                                std::size_t count) const {
    std::vector<std::string> lines;
    std::ifstream in(logFile);
    if (!in) return lines;                       // no log yet -> no transactions
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string no, type, amt, bal, when;
        std::getline(ss, no, '|');   std::getline(ss, type, '|');
        std::getline(ss, amt, '|');  std::getline(ss, bal, '|');
        std::getline(ss, when);
        if (no != std::to_string(accountNo)) continue;
        std::ostringstream os;
        os << when << "  " << std::left << std::setw(13) << type
           << " Rs. " << std::right << std::setw(9) << amt
           << "   Bal: Rs. " << bal;
        lines.push_back(os.str());
    }
    if (lines.size() > count)
        lines.erase(lines.begin(), lines.end() - static_cast<std::ptrdiff_t>(count));
    return lines;
}

std::string Bank::todayDate() {
    std::time_t t = std::time(nullptr);
    char buf[16];
    std::strftime(buf, sizeof(buf), "%Y%m%d", std::localtime(&t));
    return buf;
}

std::string Bank::timeStamp() {
    std::time_t t = std::time(nullptr);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M:%S", std::localtime(&t));
    return buf;
}
