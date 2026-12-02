// ATM.cpp - Implementation of the ATM user interface
#include "ATM.h"
#include "Exceptions.h"
#include <iostream>
#include <iomanip>
#include <cctype>

using std::cout;
using std::cin;

ATM::ATM(Bank& b) : bank(b), current(nullptr) {}

// ---------- input helpers (validation + exceptions) ----------
std::string ATM::readLine(const std::string& prompt) const {
    cout << prompt;
    std::string s;
    if (!std::getline(cin, s)) throw InputClosedException();
    return s;
}

int ATM::readInt(const std::string& prompt) const {
    std::string s = readLine(prompt);
    if (s.empty() || s.size() > 9)
        throw InvalidInputException("Please enter a valid whole number.");
    for (char c : s)
        if (!std::isdigit(static_cast<unsigned char>(c)))
            throw InvalidInputException(
                "Please enter digits only (no letters or symbols).");
    return std::stoi(s);
}

double ATM::readAmount(const std::string& prompt) const {
    std::string s = readLine(prompt);
    int dots = 0;
    if (s.empty() || s.size() > 12)
        throw InvalidAmountException("Please enter a valid amount.");
    for (char c : s) {
        if (c == '.') ++dots;
        else if (!std::isdigit(static_cast<unsigned char>(c)))
            throw InvalidAmountException(
                "Amount must contain digits only (no letters, signs or symbols).");
    }
    if (dots > 1 || s == ".")
        throw InvalidAmountException("Please enter a valid amount.");
    return std::stod(s);
}

// ---------- main loop ----------
void ATM::run() {
    cout << "=====================================\n"
         << "      ATM SIMULATION SYSTEM (C++)\n"
         << "=====================================\n";
    bool running = true;
    try {
        while (running) {
            cout << "\n------------ MAIN MENU ------------\n"
                 << "1. Insert Card (Login)    2. Exit\n";
            try {
                int choice = readInt("Enter choice: ");
                if (choice == 1) {
                    login();
                    sessionMenu();
                } else if (choice == 2) {
                    running = false;
                } else {
                    cout << "[ERROR] Invalid choice. Please select 1 or 2.\n";
                }
            } catch (const InputClosedException&) {
                throw;                                   // handled by the outer catch
            } catch (const ATMException& e) {
                cout << "[ERROR] " << e.what() << '\n';
            }
        }
    } catch (const InputClosedException&) {
        cout << "\n[INFO] Input closed. Shutting down.\n";
    }
    cout << "Thank you for using the ATM. Goodbye!\n";
}

void ATM::login() {
    int no  = readInt("Enter account number: ");
    int pin = readInt("Enter 4-digit PIN: ");
    current = &bank.authenticate(no, pin);       // throws on any failure
    cout << "\nLogin successful. Welcome, " << current->getHolderName() << "!\n";
}

void ATM::sessionMenu() {
    bool active = true;
    while (active) {
        cout << "\n---------- ACCOUNT MENU ----------\n"
             << "1. Check Balance     2. Deposit\n"
             << "3. Withdraw          4. Fund Transfer\n"
             << "5. Mini Statement    6. Change PIN\n"
             << "7. Logout\n";
        try {
            switch (readInt("Enter choice: ")) {
                case 1: showBalance();       break;
                case 2: doDeposit();         break;
                case 3: doWithdraw();        break;
                case 4: doTransfer();        break;
                case 5: showMiniStatement(); break;
                case 6: doChangePin();       break;
                case 7: active = false;      break;
                default: cout << "[ERROR] Invalid choice. Please select 1 to 7.\n";
            }
        } catch (const InputClosedException&) {
            current = nullptr;
            throw;
        } catch (const ATMException& e) {
            cout << "[ERROR] " << e.what() << '\n';
        }
    }
    current = nullptr;
    cout << "You have been logged out.\n";
}

// ---------- transactions ----------
void ATM::commit(const std::string& type, double amount) {
    bank.saveAccounts();
    bank.logTransaction(current->getAccountNo(), type, amount, current->getBalance());
}

void ATM::showBalance() const {
    cout << std::fixed << std::setprecision(2)
         << "Available balance: Rs. " << current->getBalance() << '\n';
}

void ATM::doDeposit() {
    double amt = readAmount("Enter deposit amount (Rs.): ");
    current->deposit(amt);
    commit("DEPOSIT", amt);
    cout << std::fixed << std::setprecision(2)
         << "[SUCCESS] Rs. " << amt << " deposited. New balance: Rs. "
         << current->getBalance() << '\n';
}

void ATM::doWithdraw() {
    double amt = readAmount("Enter withdrawal amount (multiples of 100): ");
    current->withdraw(amt, Bank::todayDate());
    commit("WITHDRAW", amt);
    cout << std::fixed << std::setprecision(2)
         << "[SUCCESS] Please collect your cash: Rs. " << amt
         << ". New balance: Rs. " << current->getBalance() << '\n';
}

void ATM::doTransfer() {
    int    to  = readInt("Enter destination account number: ");
    double amt = readAmount("Enter amount to transfer (Rs.): ");
    bank.transfer(*current, to, amt);
    cout << std::fixed << std::setprecision(2)
         << "[SUCCESS] Rs. " << amt << " transferred to account " << to
         << ". New balance: Rs. " << current->getBalance() << '\n';
}

void ATM::showMiniStatement() const {
    auto lines = bank.getMiniStatement(current->getAccountNo());
    cout << "\n--- Last " << lines.size() << " transaction(s) ---\n";
    if (lines.empty()) cout << "No transactions found.\n";
    for (const std::string& l : lines) cout << l << '\n';
}

void ATM::doChangePin() {
    int oldPin = readInt("Enter current PIN: ");
    int newPin = readInt("Enter new 4-digit PIN: ");
    current->changePin(oldPin, newPin);
    bank.saveAccounts();
    cout << "[SUCCESS] PIN changed successfully.\n";
}
