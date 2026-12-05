#include <iostream>
#include "LoanApplication.h"

int main() {
    Client client("Ivan Ivanenko", "1234567890", 30, 25000);
    LoanApplication app(1, client, 100000, 12);

    std::cout << "Application #" << app.id() << " for " << app.client().name()
              << "\nAmount: " << app.amount() << " UAH, term: " << app.months()
              << " months\nStatus: " << statusToString(app.status()) << "\n";
}
