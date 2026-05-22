#include "AuthManager.h"

bool AuthManager::login(const QString& username, const QString& password, User& userOut) const
{
    const QString cleanUsername = username.trimmed();

    // Starter account for the offline version:
    // username: player
    // password: password
    if (cleanUsername == "player" && password == "password") {
        userOut = User(cleanUsername, 0.0);
        return true;
    }

    return false;
}
