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

    m_passwordInput = new QLineEdit();
    m_passwordInput->setPlaceholderText("Password");
    m_passwordInput->setEchoMode(QLineEdit::Password);

    auto* formLayout = new QFormLayout();
    formLayout->addRow("Username", m_usernameInput);
    formLayout->addRow("Password", m_passwordInput);

    auto* loginButton = new QPushButton("Sign In");
    loginButton->setObjectName("PrimaryButton");

    m_messageLabel = new QLabel("Starter login: player / password");
    m_messageLabel->setObjectName("MessageLabel");
    m_messageLabel->setAlignment(Qt::AlignCenter);

    auto* panel = new QWidget();
    panel->setMaximumWidth(430);

    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setSpacing(16);
    panelLayout->addWidget(title);
    panelLayout->addWidget(subtitle);
    panelLayout->addSpacing(10);
    panelLayout->addLayout(formLayout);
    panelLayout->addWidget(loginButton);
    panelLayout->addWidget(m_messageLabel);

    auto* outerLayout = new QHBoxLayout(this);
    outerLayout->addStretch();
    outerLayout->addWidget(panel);
    outerLayout->addStretch();

    connect(loginButton, &QPushButton::clicked, this, [this]() {
        emit loginRequested(m_usernameInput->text(), m_passwordInput->text());
    });

    connect(m_passwordInput, &QLineEdit::returnPressed, this, [this]() {
        emit loginRequested(m_usernameInput->text(), m_passwordInput->text());
    });
}

void LoginScreen::clearForm()
{
    m_usernameInput->clear();
    m_passwordInput->clear();
    m_messageLabel->setText("Starter login: player / password");
}

void LoginScreen::showLoginError(const QString& message)
{
    m_messageLabel->setText(message);
}
