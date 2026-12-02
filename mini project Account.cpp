// Account.cpp - Implementation of the Account class
#include "Account.h"
#include "Exceptions.h"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <vector>

Account::Account()
    : accountNo(0), pin(0), balance(0.0), locked(false),
      failedAttempts(0), withdrawnToday(0.0), lastWithdrawDate("00000000") {}

Account::Account(int no, const std::string& name, int pinCode, double openingBalance)
    : accountNo(no), holderName(name), pin(pinCode), balance(openingBalance),
      locked(false), failedAttempts(0), withdrawnToday(0.0),
      lastWithdrawDate("00000000")
{
    if (no <= 0 || name.empty() || pinCode < 1000 || pinCode > 9999 ||
        openingBalance < 0)
        throw InvalidInputException("Invalid account details supplied.");
}

int         Account::getAccountNo()  const { return accountNo; }
std::string Account::getHolderName() const { return holderName; }
double      Account::getBalance()    const { return balance; }
bool        Account::isLocked()      const { return locked; }

void Account::verifyPin(int enteredPin) {
    if (locked) throw AccountLockedException();
    if (enteredPin != pin) {
        ++failedAttempts;
        if (failedAttempts >= MAX_ATTEMPTS) {
            locked = true;
            throw AccountLockedException();
        }
        throw InvalidPinException(MAX_ATTEMPTS - failedAttempts);
    }
    failedAttempts = 0;
}

void Account::deposit(double amount) {
    if (amount <= 0)
        throw InvalidAmountException("Deposit amount must be greater than zero.");
    balance += amount;
}

void Account::debit(double amount) {
    if (amount <= 0)
        throw InvalidAmountException("Amount must be greater than zero.");
    if (amount > balance)
        throw InsufficientFundsException(balance);
    balance -= amount;
}

void Account::credit(double amount) {
    if (amount <= 0)
        throw InvalidAmountException("Amount must be greater than zero.");
    balance += amount;
}

void Account::withdraw(double amount, const std::string& today) {
    if (amount <= 0 || std::fmod(amount, 100.0) != 0.0)
        throw InvalidAmountException(
            "Withdrawal must be a positive multiple of Rs. 100.");
    if (lastWithdrawDate != today) {          // new day -> reset the daily counter
        withdrawnToday   = 0.0;
        lastWithdrawDate = today;
    }
    if (withdrawnToday + amount > DAILY_LIMIT)
        throw DailyLimitExceededException(DAILY_LIMIT - withdrawnToday);
    debit(amount);                            // may throw InsufficientFundsException
    withdrawnToday += amount;
}

void Account::changePin(int oldPin, int newPin) {
    if (oldPin != pin)
        throw InvalidPinException(std::string("Current PIN is incorrect."));
    if (newPin < 1000 || newPin > 9999)
        throw InvalidInputException("New PIN must be exactly 4 digits (1000-9999).");
    if (newPin == oldPin)
        throw InvalidInputException("New PIN must be different from the current PIN.");
    pin = newPin;
}

// Record layout: accNo|name|pin|balance|locked|withdrawnToday|lastWithdrawDate
std::string Account::toRecord() const {
    std::ostringstream os;
    os << accountNo << '|' << holderName << '|' << pin << '|'
       << std::fixed << std::setprecision(2) << balance << '|'
       << (locked ? 1 : 0) << '|' << withdrawnToday << '|' << lastWithdrawDate;
    return os.str();
}

Account Account::fromRecord(const std::string& line) {
    std::vector<std::string> f;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, '|')) f.push_back(item);
    if (f.size() != 7)
        throw CorruptDataException("Corrupt record in data file: \"" + line + "\"");
    try {
        Account a(std::stoi(f[0]), f[1], std::stoi(f[2]), std::stod(f[3]));
        a.locked           = (f[4] == "1");
        a.withdrawnToday   = std::stod(f[5]);
        a.lastWithdrawDate = f[6];
        return a;
    } catch (const std::invalid_argument&) {
        throw CorruptDataException("Corrupt record in data file: \"" + line + "\"");
    } catch (const std::out_of_range&) {
        throw CorruptDataException("Corrupt record in data file: \"" + line + "\"");
    } catch (const InvalidInputException&) {
        throw CorruptDataException("Corrupt record in data file: \"" + line + "\"");
    }
}
