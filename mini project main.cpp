// main.cpp - Entry point of the ATM Simulation System
#include "ATM.h"
#include "Bank.h"
#include "Exceptions.h"
#include <iostream>

int main() {
    Bank bank("accounts.dat", "transactions.log");

    try {
        bank.loadAccounts();
        std::cout << "[INFO] Account data loaded from accounts.dat\n";
    } catch (const CorruptDataException& e) {          // derived class caught first
        std::cerr << "[FATAL] " << e.what() << "\nPlease repair or delete the file.\n";
        return 1;
    } catch (const FileException& e) {
        std::cout << "[WARN] " << e.what() << "\n"
                  << "[INFO] Creating default accounts...\n";
        bank.createDefaultAccounts();
        try {
            bank.saveAccounts();
        } catch (const FileException& e2) {
            std::cerr << "[FATAL] " << e2.what() << '\n';
            return 1;
        }
    }

    ATM atm(bank);
    atm.run();
    return 0;
}
