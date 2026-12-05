#pragma once
#include <string>
#include "LoanApplication.h"

struct StageResult {
    bool passed;
    std::string message;
};

class Stage {
public:
    virtual ~Stage() = default;
    virtual std::string name() const = 0;
    virtual Status requiredStatus() const = 0;
    virtual Status nextStatus() const = 0;
    virtual StageResult execute(LoanApplication& app) const = 0;
};
