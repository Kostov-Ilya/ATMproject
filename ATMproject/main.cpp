#include "atm.h"

int main() {
    ATM atm("ATM-JPMorgan", 200, 5000);
    atm.LoadBills(10, 5, 4, 2);
    cout << atm.toString() << "\n";
    cout << "\nTrying to withdraw 2700" << "\n";
    atm.Withdraw(2700);
    cout << atm.toString() << "\n";
    cout << "\nTrying to withdraw 50 (limit violation)" << "\n";
    atm.Withdraw(50);
    cout << "\nTrying to withdraw 6000 (limit violation)" << "\n";
    atm.Withdraw(6000);
}