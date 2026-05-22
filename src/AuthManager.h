#pragma once

#include "User.h"

#include <QString>

class AuthManager {
public:
    // Local starter login. Later, this method can call an online API instead.
    bool login(const QString& username, const QString& password, User& userOut) const;
};
