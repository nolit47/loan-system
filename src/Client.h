#pragma once
#include <string>

class Client {
public:
    Client(std::string name, std::string inn, int age,
           double monthlyIncome, bool hasOverdue = false)
        : name_(std::move(name)), inn_(std::move(inn)), age_(age),
          income_(monthlyIncome), hasOverdue_(hasOverdue) {}

    const std::string& name() const { return name_; }
    const std::string& inn() const { return inn_; }
    int age() const { return age_; }
    double income() const { return income_; }
    bool hasOverdue() const { return hasOverdue_; }

private:
    std::string name_;
    std::string inn_;
    int age_;
    double income_;
    bool hasOverdue_;
};
