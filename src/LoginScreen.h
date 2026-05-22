#pragma once

#include <QLineEdit>
#include <QLabel>
#include <QWidget>

class LoginScreen : public QWidget {
    Q_OBJECT

public:
    explicit LoginScreen(QWidget* parent = nullptr);
    void clearForm();

signals:
    void loginRequested(const QString& username, const QString& password);

public slots:
    void showLoginError(const QString& message);

private:
    QLineEdit* m_usernameInput = nullptr;
    QLineEdit* m_passwordInput = nullptr;
    QLabel* m_messageLabel = nullptr;
};
