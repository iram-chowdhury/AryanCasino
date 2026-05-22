#pragma once

#include "User.h"

class BalanceManager {
public:
    explicit BalanceManager(User* user = nullptr);

    void setUser(User* user);
    double currentBalance() const;

    void addBalance(double amount);
    bool canAfford(double amount) const;
    bool deductBet(double amount);
    void addWinnings(double amount);

private:
    User* m_user = nullptr;
};
