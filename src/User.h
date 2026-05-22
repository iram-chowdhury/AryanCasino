#pragma once

#include <QString>

class User {
public:
    User() = default;
    User(const QString& username, double startingBalance);

    QString username() const;
    double balance() const;
    void setBalance(double balance);

private:
    QString m_username;
    double m_balance = 0.0;
};
