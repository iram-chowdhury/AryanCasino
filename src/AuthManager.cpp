#include "AuthManager.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QStandardPaths>

AuthManager::AuthManager()
{
    loadUsers();
    seedStarterAccount();
}

bool AuthManager::login(const QString& username, const QString& password, User& userOut)
{
    const QString key = normalizedUsername(username);

    if (key.isEmpty() || !m_users.contains(key)) {
        return false;
    }

    const StoredUser storedUser = m_users.value(key);
    if (storedUser.passwordHash == hashPassword(storedUser.username, password)) {
        userOut = User(storedUser.username, storedUser.balance);
        return true;
    }

    return false;
}

bool AuthManager::registerUser(const QString& username, const QString& password, User& userOut, QString& errorOut)
{
    const QString cleanUsername = username.trimmed();
    const QString key = normalizedUsername(cleanUsername);

    if (key.isEmpty()) {
        errorOut = "Enter a username.";
        return false;
    }

    if (password.length() < 4) {
        errorOut = "Password must be at least 4 characters.";
        return false;
    }

    if (m_users.contains(key)) {
        errorOut = "That username is already registered.";
        return false;
    }

    StoredUser storedUser;
    storedUser.username = cleanUsername;
    storedUser.passwordHash = hashPassword(cleanUsername, password);
    storedUser.balance = 0.0;

    m_users.insert(key, storedUser);
    saveUsers();

    userOut = User(storedUser.username, storedUser.balance);
    return true;
}

void AuthManager::saveUser(const User& user)
{
    const QString key = normalizedUsername(user.username());

    if (key.isEmpty() || !m_users.contains(key)) {
        return;
    }

    StoredUser storedUser = m_users.value(key);
    storedUser.balance = user.balance();
    m_users.insert(key, storedUser);
    saveUsers();
}

QString AuthManager::normalizedUsername(const QString& username)
{
    return username.trimmed().toLower();
}

QString AuthManager::hashPassword(const QString& username, const QString& password)
{
    const QString normalized = normalizedUsername(username);
    const QByteArray input = QString("%1:%2").arg(normalized, password).toUtf8();
    return QString::fromLatin1(QCryptographicHash::hash(input, QCryptographicHash::Sha256).toHex());
}

QString AuthManager::usersFilePath() const
{
    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(dataDir).filePath("users.json");
}

void AuthManager::loadUsers()
{
    QFile file(usersFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }

    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    const QJsonArray users = document.object().value("users").toArray();

    for (const QJsonValue& value : users) {
        const QJsonObject object = value.toObject();
        StoredUser storedUser;
        storedUser.username = object.value("username").toString().trimmed();
        storedUser.passwordHash = object.value("passwordHash").toString();
        storedUser.balance = object.value("balance").toDouble(0.0);

        const QString key = normalizedUsername(storedUser.username);
        if (!key.isEmpty() && !storedUser.passwordHash.isEmpty()) {
            m_users.insert(key, storedUser);
        }
    }
}

void AuthManager::saveUsers() const
{
    const QString filePath = usersFilePath();
    QDir().mkpath(QFileInfo(filePath).absolutePath());

    QJsonArray users;
    for (const StoredUser& storedUser : m_users) {
        QJsonObject object;
        object.insert("username", storedUser.username);
        object.insert("passwordHash", storedUser.passwordHash);
        object.insert("balance", storedUser.balance);
        users.append(object);
    }

    QJsonObject root;
    root.insert("users", users);

    QSaveFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        return;
    }

    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    file.commit();
}

void AuthManager::seedStarterAccount()
{
    const QString key = normalizedUsername("player");
    if (m_users.contains(key)) {
        return;
    }

    StoredUser storedUser;
    storedUser.username = "player";
    storedUser.passwordHash = hashPassword(storedUser.username, "password");
    storedUser.balance = 0.0;
    m_users.insert(key, storedUser);
    saveUsers();
}
