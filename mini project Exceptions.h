// Exceptions.h - Custom exception hierarchy for the ATM Simulation System
#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>
#include <sstream>
#include <iomanip>

// Base class: every ATM-specific error derives from this one.
class ATMException : public std::runtime_error {
public:
    explicit ATMException(const std::string& msg) : std::runtime_error(msg) {}
};

class InvalidInputException : public ATMException {
public:
    explicit InvalidInputException(const std::string& msg) : ATMException(msg) {}
};

class InvalidAmountException : public ATMException {
public:
    explicit InvalidAmountException(const std::string& msg) : ATMException(msg) {}
};

class InsufficientFundsException : public ATMException {
public:
    explicit InsufficientFundsException(double available)
        : ATMException(build(available)) {}
private:
    static std::string build(double available) {
        std::ostringstream os;
        os << "Insufficient funds. Available balance: Rs. "
           << std::fixed << std::setprecision(2) << available;
        return os.str();
    }
};

class DailyLimitExceededException : public ATMException {
public:
    explicit DailyLimitExceededException(double remaining)
        : ATMException(build(remaining)) {}
private:
    static std::string build(double remaining) {
        std::ostringstream os;
        os << "Daily withdrawal limit exceeded. Remaining limit today: Rs. "
           << std::fixed << std::setprecision(2) << remaining;
        return os.str();
    }
};

class InvalidPinException : public ATMException {
public:
    explicit InvalidPinException(int attemptsLeft)
        : ATMException("Invalid PIN. " + std::to_string(attemptsLeft) +
                       " attempt(s) remaining.") {}
    explicit InvalidPinException(const std::string& msg) : ATMException(msg) {}
};

class AccountLockedException : public ATMException {
public:
    AccountLockedException()
        : ATMException("Account is LOCKED due to repeated wrong PIN entries. "
                       "Please contact the bank.") {}
};

class AccountNotFoundException : public ATMException {
public:
    AccountNotFoundException() : ATMException("Account not found.") {}
};

// Raised when the user closes the input stream (Ctrl+D / end of piped input).
class InputClosedException : public ATMException {
public:
    InputClosedException() : ATMException("Input stream closed.") {}
};

// ----- File related errors -----
class FileException : public ATMException {
public:
    explicit FileException(const std::string& msg) : ATMException(msg) {}
};

class CorruptDataException : public FileException {
public:
    explicit CorruptDataException(const std::string& msg) : FileException(msg) {}
};

#endif // EXCEPTIONS_H
