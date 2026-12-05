#pragma once
#include "Stage.h"

class ScoringStage : public Stage {
public:
    std::string name() const override { return "Scoring"; }
    Status requiredStatus() const override { return Status::DataChecked; }
    Status nextStatus() const override { return Status::Scored; }

    StageResult execute(LoanApplication& app) const override {
        const Client& c = app.client();
        int score = 0;

        double payment = app.amount() / app.months();
        double ratio = c.income() / payment;
        if (ratio >= 4.0)      score += 50;
        else if (ratio >= 3.0) score += 40;
        else if (ratio >= 2.0) score += 25;
        else if (ratio >= 1.5) score += 10;

        if (c.age() >= 25 && c.age() <= 55) score += 20;
        else                                score += 10;

        if (!c.hasOverdue()) score += 30;

        app.setScore(score);
        return {true, "Score calculated: " + std::to_string(score) + " / 100"};
    }
};
