#include "BalanceManager.h"

BalanceManager::BalanceManager(User* user)
    : m_user(user)
{
}

void BalanceManager::setUser(User* user)
{
    m_user = user;
}

double BalanceManager::currentBalance() const
{
    return m_user ? m_user->balance() : 0.0;
}

void BalanceManager::addBalance(double amount)
{
    if (!m_user || amount <= 0.0) {
        return;
    }

    m_user->setBalance(m_user->balance() + amount);
}

bool BalanceManager::canAfford(double amount) const
{
    return m_user && amount > 0.0 && m_user->balance() >= amount;
}

bool BalanceManager::deductBet(double amount)
{
    if (!canAfford(amount)) {
        return false;
    }

    m_user->setBalance(m_user->balance() - amount);
    return true;
}

void BalanceManager::addWinnings(double amount)
{
    if (!m_user || amount <= 0.0) {
        return;
    }

    m_user->setBalance(m_user->balance() + amount);
}
