#pragma once
#include <memory>
#include <vector>
#include "Stage.h"

class LoanProcess {
public:
    void addStage(std::unique_ptr<Stage> stage) {
        stages_.push_back(std::move(stage));
    }

    StageResult advance(LoanApplication& app) const {
        if (app.status() == Status::Rejected || app.status() == Status::Cancelled)
            return {false, "Application is closed: " + statusToString(app.status())};

        for (const auto& stage : stages_) {
            if (stage->requiredStatus() != app.status()) continue;

            StageResult result = stage->execute(app);
            if (result.passed) {
                app.setStatus(stage->nextStatus());
            } else {
                app.setStatus(Status::Rejected);
            }
            result.message = stage->name() + ": " + result.message;
            return result;
        }
        return {false, "No stage available for status: " + statusToString(app.status())};
    }

private:
    std::vector<std::unique_ptr<Stage>> stages_;
};
