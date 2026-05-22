#include "User.h"

User::User(const QString& username, double startingBalance)
    : m_username(username),
      m_balance(startingBalance)
{
}

QString User::username() const
{
    return m_username;
}

double User::balance() const
{
    return m_balance;
}

void User::setBalance(double balance)
{
    m_balance = balance;
}
