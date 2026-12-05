#pragma once
#include <string>
#include "Client.h"

enum class Status {
    Submitted,
    DataChecked,
    Scored,
    Approved,
    Signed,
    Disbursed,
    Rejected,
    Cancelled
};

inline std::string statusToString(Status s) {
    switch (s) {
        case Status::Submitted:   return "Submitted";
        case Status::DataChecked: return "Data checked";
        case Status::Scored:      return "Scored";
        case Status::Approved:    return "Approved";
        case Status::Signed:      return "Contract signed";
        case Status::Disbursed:   return "Funds disbursed";
        case Status::Rejected:    return "Rejected";
        case Status::Cancelled:   return "Cancelled";
    }
    return "Unknown";
}

class LoanApplication {
public:
    LoanApplication(int id, Client client, double amount, int months)
        : id_(id), client_(std::move(client)), amount_(amount), months_(months) {}

    int id() const { return id_; }
    const Client& client() const { return client_; }
    double amount() const { return amount_; }
    int months() const { return months_; }
    Status status() const { return status_; }
    void setStatus(Status s) { status_ = s; }
    int score() const { return score_; }
    void setScore(int score) { score_ = score; }

private:
    int id_;
    Client client_;
    double amount_;
    int months_;
    Status status_ = Status::Submitted;
    int score_ = 0;
};
