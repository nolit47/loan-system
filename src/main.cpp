#include <iostream>
#include "LoanProcess.h"
#include "DataCheckStage.h"
#include "ScoringStage.h"

void run(LoanProcess& process, LoanApplication& app) {
    std::cout << "Application #" << app.id() << " for " << app.client().name() << "\n";
    while (true) {
        StageResult r = process.advance(app);
        std::cout << "  " << r.message << " -> " << statusToString(app.status()) << "\n";
        if (!r.passed) break;
    }
    std::cout << "\n";
}

int main() {
    LoanProcess process;
    process.addStage(std::make_unique<DataCheckStage>());
    process.addStage(std::make_unique<ScoringStage>());

    LoanApplication good(1, Client("Ivan Ivanenko", "1234567890", 30, 25000), 100000, 12);
    LoanApplication minor(2, Client("Petro Petrenko", "0987654321", 17, 15000), 50000, 12);

    run(process, good);
    run(process, minor);
}
