#pragma once
#include <cctype>
#include "Stage.h"

class DataCheckStage : public Stage {
public:
    std::string name() const override { return "Data check"; }
    Status requiredStatus() const override { return Status::Submitted; }
    Status nextStatus() const override { return Status::DataChecked; }

    StageResult execute(LoanApplication& app) const override {
        const Client& c = app.client();

        if (c.name().empty())
            return {false, "Client name is empty"};
        if (!validInn(c.inn()))
            return {false, "INN must contain exactly 10 digits"};
        if (c.age() < 18)
            return {false, "Client must be at least 18 years old"};
        if (c.age() > 75)
            return {false, "Client is older than 75 years"};
        if (c.income() <= 0)
            return {false, "Client has no confirmed income"};
        if (app.amount() < 1000 || app.amount() > 1000000)
            return {false, "Amount must be between 1000 and 1000000"};
        if (app.months() < 3 || app.months() > 120)
            return {false, "Term must be between 3 and 120 months"};

        return {true, "Client data is valid"};
    }

private:
    static bool validInn(const std::string& inn) {
        if (inn.size() != 10) return false;
        for (char ch : inn)
            if (!std::isdigit(static_cast<unsigned char>(ch))) return false;
        return true;
    }
};
