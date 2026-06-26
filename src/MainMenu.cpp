#include "MainMenu.h"

#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>

MainMenu::MainMenu(BalanceManager* balanceManager, QWidget* parent)
    : QWidget(parent),
      m_balanceManager(balanceManager)
{
    auto* title = new QLabel("Aryan Casino");
    title->setObjectName("TitleLabel");
    title->setAlignment(Qt::AlignCenter);

    auto* addBalanceButton = new QPushButton("Add Balance");
    auto* slotMachineButton = new QPushButton("Slot Machine");
    auto* blackjackButton = new QPushButton("Blackjack");
    auto* settingsButton = new QPushButton("Settings");
    auto* signOutButton = new QPushButton("Sign Out");
    signOutButton->setObjectName("DangerButton");

    m_balanceLabel = new QLabel();
    m_balanceLabel->setObjectName("BalanceLabel");
    m_balanceLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto* menuLayout = new QVBoxLayout();
    menuLayout->setSpacing(14);
    menuLayout->addWidget(addBalanceButton);
    menuLayout->addWidget(slotMachineButton);
    menuLayout->addWidget(blackjackButton);
    menuLayout->addWidget(settingsButton);
    menuLayout->addWidget(signOutButton);

    auto* centerPanel = new QWidget();
    centerPanel->setMaximumWidth(360);
    auto* centerLayout = new QVBoxLayout(centerPanel);
    centerLayout->setSpacing(28);
    centerLayout->addWidget(title);
    centerLayout->addLayout(menuLayout);

    auto* pageLayout = new QVBoxLayout(this);
    pageLayout->addStretch();

    auto* centerRow = new QHBoxLayout();
    centerRow->addStretch();
    centerRow->addWidget(centerPanel);
    centerRow->addStretch();
    pageLayout->addLayout(centerRow);

    pageLayout->addStretch();
    pageLayout->addWidget(m_balanceLabel);

    connect(addBalanceButton, &QPushButton::clicked, this, &MainMenu::addBalanceRequested);
    connect(slotMachineButton, &QPushButton::clicked, this, &MainMenu::slotMachineRequested);
    connect(blackjackButton, &QPushButton::clicked, this, &MainMenu::blackjackRequested);
    connect(settingsButton, &QPushButton::clicked, this, &MainMenu::settingsRequested);
    connect(signOutButton, &QPushButton::clicked, this, &MainMenu::signOutRequested);

    refreshBalance();
}

void MainMenu::refreshBalance()
{
    const double balance = m_balanceManager ? m_balanceManager->currentBalance() : 0.0;
    m_balanceLabel->setText(QString("Balance: $%1").arg(balance, 0, 'f', 2));
}
