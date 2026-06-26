#include "LoginScreen.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>

LoginScreen::LoginScreen(QWidget* parent)
    : QWidget(parent)
{
    auto* title = new QLabel("Aryan Casino");
    title->setObjectName("TitleLabel");
    title->setAlignment(Qt::AlignCenter);

    auto* subtitle = new QLabel("Virtual credits only. No real money, payments, or cash-out.");
    subtitle->setObjectName("SubtitleLabel");
    subtitle->setAlignment(Qt::AlignCenter);

    m_usernameInput = new QLineEdit();
    m_usernameInput->setPlaceholderText("Username");
    m_usernameInput->setFixedWidth(240);

    m_passwordInput = new QLineEdit();
    m_passwordInput->setPlaceholderText("Password");
    m_passwordInput->setEchoMode(QLineEdit::Password);
    m_passwordInput->setFixedWidth(240);

    auto* signInFormPanel = new QWidget();
    signInFormPanel->setMaximumWidth(360);
    auto* signInFormLayout = new QVBoxLayout();
    signInFormLayout->setAlignment(Qt::AlignCenter);
    signInFormLayout->addWidget(m_usernameInput);
    signInFormLayout->addWidget(m_passwordInput);
    signInFormPanel->setLayout(signInFormLayout);

    auto* loginButton = new QPushButton("Sign In");
    loginButton->setObjectName("PrimaryButton");
    auto* registerButton = new QPushButton("Register");

    auto* signInButtonRow = new QHBoxLayout();
    signInButtonRow->addWidget(loginButton);
    signInButtonRow->addWidget(registerButton);

    auto* signInPage = new QWidget();
    auto* signInLayout = new QVBoxLayout(signInPage);
    signInLayout->setContentsMargins(0, 0, 0, 0);
    signInLayout->setSpacing(16);
    signInLayout->addWidget(signInFormPanel, 0, Qt::AlignHCenter);
    signInLayout->addLayout(signInButtonRow);

    m_registrationUsernameInput = new QLineEdit();
    m_registrationUsernameInput->setPlaceholderText("Username");
    m_registrationUsernameInput->setFixedWidth(240);

    m_registrationPasswordInput = new QLineEdit();
    m_registrationPasswordInput->setPlaceholderText("Password");
    m_registrationPasswordInput->setEchoMode(QLineEdit::Password);
    m_registrationPasswordInput->setFixedWidth(240);

    m_registrationConfirmPasswordInput = new QLineEdit();
    m_registrationConfirmPasswordInput->setPlaceholderText("Re-enter Password");
    m_registrationConfirmPasswordInput->setEchoMode(QLineEdit::Password);
    m_registrationConfirmPasswordInput->setFixedWidth(240);

    auto* registrationFormPanel = new QWidget();
    registrationFormPanel->setMaximumWidth(400);
    auto* registrationFormLayout = new QVBoxLayout();
    registrationFormLayout->setAlignment(Qt::AlignCenter);
    registrationFormLayout->addWidget(m_registrationUsernameInput);
    registrationFormLayout->addWidget(m_registrationPasswordInput);
    registrationFormLayout->addWidget(m_registrationConfirmPasswordInput);
    registrationFormPanel->setLayout(registrationFormLayout);

    auto* createAccountButton = new QPushButton("Create Account");
    createAccountButton->setObjectName("PrimaryButton");
    auto* backToSignInButton = new QPushButton("Back to Sign In");

    auto* registrationButtonRow = new QHBoxLayout();
    registrationButtonRow->addWidget(createAccountButton);
    registrationButtonRow->addWidget(backToSignInButton);

    auto* registrationPage = new QWidget();
    auto* registrationLayout = new QVBoxLayout(registrationPage);
    registrationLayout->setContentsMargins(0, 0, 0, 0);
    registrationLayout->setSpacing(16);
    registrationLayout->addWidget(registrationFormPanel, 0, Qt::AlignHCenter);
    registrationLayout->addLayout(registrationButtonRow);

    m_authStack = new QStackedWidget();
    m_authStack->addWidget(signInPage);
    m_authStack->addWidget(registrationPage);

    m_messageLabel = new QLabel("Sign in or register a local profile.");
    m_messageLabel->setObjectName("MessageLabel");
    m_messageLabel->setAlignment(Qt::AlignCenter);

    auto* panel = new QWidget();
    panel->setMaximumWidth(430);

    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setSpacing(16);
    panelLayout->addWidget(title);
    panelLayout->addWidget(subtitle);
    panelLayout->addSpacing(10);
    panelLayout->addWidget(m_authStack);
    panelLayout->addWidget(m_messageLabel);

    auto* outerLayout = new QHBoxLayout(this);
    outerLayout->addStretch();
    outerLayout->addWidget(panel);
    outerLayout->addStretch();

    connect(loginButton, &QPushButton::clicked, this, [this]() {
        emit loginRequested(m_usernameInput->text(), m_passwordInput->text());
    });

    connect(registerButton, &QPushButton::clicked, this, &LoginScreen::showRegistrationPage);
    connect(backToSignInButton, &QPushButton::clicked, this, &LoginScreen::showSignInPage);
    connect(createAccountButton, &QPushButton::clicked, this, &LoginScreen::submitRegistration);

    connect(m_passwordInput, &QLineEdit::returnPressed, this, [this]() {
        emit loginRequested(m_usernameInput->text(), m_passwordInput->text());
    });

    connect(m_registrationConfirmPasswordInput, &QLineEdit::returnPressed, this, &LoginScreen::submitRegistration);
}

void LoginScreen::clearForm()
{
    m_usernameInput->clear();
    m_passwordInput->clear();
    m_registrationUsernameInput->clear();
    m_registrationPasswordInput->clear();
    m_registrationConfirmPasswordInput->clear();
    showSignInPage();
}

void LoginScreen::showLoginError(const QString& message)
{
    m_messageLabel->setText(message);
}

void LoginScreen::showSignInPage()
{
    m_authStack->setCurrentIndex(0);
    m_messageLabel->setText("Sign in or register a local profile.");
}

void LoginScreen::showRegistrationPage()
{
    m_authStack->setCurrentIndex(1);
    m_messageLabel->setText("Create a local profile.");
}

void LoginScreen::submitRegistration()
{
    if (m_registrationPasswordInput->text() != m_registrationConfirmPasswordInput->text()) {
        m_messageLabel->setText("Passwords do not match.");
        return;
    }

    emit registrationRequested(m_registrationUsernameInput->text(), m_registrationPasswordInput->text());
}
