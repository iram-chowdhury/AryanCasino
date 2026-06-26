#pragma once

#include "User.h"

#include <QHash>
#include <QString>

class AuthManager {
public:
    AuthManager();

    bool login(const QString& username, const QString& password, User& userOut);
    bool registerUser(const QString& username, const QString& password, User& userOut, QString& errorOut);
    void saveUser(const User& user);

private:
    struct StoredUser {
        QString username;
        QString passwordHash;
        double balance = 0.0;
    };

    static QString normalizedUsername(const QString& username);
    static QString hashPassword(const QString& username, const QString& password);

    QString usersFilePath() const;
    void loadUsers();
    void saveUsers() const;
    void seedStarterAccount();

    QHash<QString, StoredUser> m_users;
};
