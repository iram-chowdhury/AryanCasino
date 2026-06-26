#pragma once

#include <QLineEdit>
#include <QLabel>
#include <QStackedWidget>
#include <QWidget>

class LoginScreen : public QWidget {
    Q_OBJECT

public:
    explicit LoginScreen(QWidget* parent = nullptr);
    void clearForm();

signals:
    void loginRequested(const QString& username, const QString& password);
    void registrationRequested(const QString& username, const QString& password);

public slots:
    void showLoginError(const QString& message);

private:
    void showSignInPage();
    void showRegistrationPage();
    void submitRegistration();

    QStackedWidget* m_authStack = nullptr;
    QLineEdit* m_usernameInput = nullptr;
    QLineEdit* m_passwordInput = nullptr;
    QLineEdit* m_registrationUsernameInput = nullptr;
    QLineEdit* m_registrationPasswordInput = nullptr;
    QLineEdit* m_registrationConfirmPasswordInput = nullptr;
    QLabel* m_messageLabel = nullptr;
};
