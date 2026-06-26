#include "SlotMachine.h"

#include <QHBoxLayout>
#include <QPushButton>
#include <QStringList>
#include <QVBoxLayout>

SlotMachine::SlotMachine(BalanceManager* balanceManager, QWidget* parent)
    : GameScreen(parent),
      m_balanceManager(balanceManager),
      m_rng(std::random_device{}())
{
    auto* title = new QLabel("Slot Machine");
    title->setObjectName("TitleLabel");
    title->setAlignment(Qt::AlignCenter);

    m_balanceLabel = new QLabel();
    m_balanceLabel->setObjectName("BalanceLabel");
    m_balanceLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    m_slotOne = new QLabel("CHERRY");
    m_slotTwo = new QLabel("LEMON");
    m_slotThree = new QLabel("SEVEN");

    for (QLabel* slot : {m_slotOne, m_slotTwo, m_slotThree}) {
        slot->setObjectName("SlotSymbol");
        slot->setAlignment(Qt::AlignCenter);
        slot->setMinimumWidth(125);
    }

    auto* slotRow = new QHBoxLayout();
    slotRow->setSpacing(16);
    slotRow->addWidget(m_slotOne);
    slotRow->addWidget(m_slotTwo);
    slotRow->addWidget(m_slotThree);

    m_betSelector = new QComboBox();
    m_betSelector->addItem("$1.00 - Normal", 1.0);
    m_betSelector->addItem("$2.00 - Higher", 2.0);
    m_betSelector->addItem("$5.00 - Much Higher", 5.0);
    m_betSelector->addItem("$10.00 - Highest", 10.0);

    m_spinButton = new QPushButton("Spin");
    m_spinButton->setObjectName("PrimaryButton");

    m_doubleDownButton = new QPushButton("Double Down");
    m_keepWinningsButton = new QPushButton("Continue");

    m_messageLabel = new QLabel("Choose a bet and spin.");
    m_messageLabel->setObjectName("MessageLabel");
    m_messageLabel->setAlignment(Qt::AlignCenter);
    m_messageLabel->setWordWrap(true);

    auto* doubleDownRow = new QHBoxLayout();
    doubleDownRow->addWidget(m_doubleDownButton);
    doubleDownRow->addWidget(m_keepWinningsButton);

    auto* backButton = new QPushButton("Back");

    auto* controlsRow = new QHBoxLayout();
    controlsRow->addWidget(m_betSelector);
    controlsRow->addWidget(m_spinButton);

    auto* panel = new QWidget();
    panel->setMaximumWidth(620);
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setSpacing(18);
    panelLayout->addWidget(title);
    panelLayout->addLayout(slotRow);
    panelLayout->addLayout(controlsRow);
    panelLayout->addLayout(doubleDownRow);
    panelLayout->addWidget(m_messageLabel);
    panelLayout->addWidget(backButton);

    auto* pageLayout = new QVBoxLayout(this);
    pageLayout->addStretch();

    auto* centerRow = new QHBoxLayout();
    centerRow->addStretch();
    centerRow->addWidget(panel);
    centerRow->addStretch();
    pageLayout->addLayout(centerRow);

    pageLayout->addStretch();
    pageLayout->addWidget(m_balanceLabel);

    m_spinTimer = new QTimer(this);
    m_spinTimer->setInterval(90);

    connect(m_spinButton, &QPushButton::clicked, this, &SlotMachine::spin);
    connect(m_spinTimer, &QTimer::timeout, this, &SlotMachine::animateSpin);
    connect(m_doubleDownButton, &QPushButton::clicked, this, &SlotMachine::doubleDown);
    connect(m_keepWinningsButton, &QPushButton::clicked, this, &SlotMachine::continueAfterWin);
    connect(backButton, &QPushButton::clicked, this, &SlotMachine::returnToMenu);

    setDoubleDownVisible(false);
    refreshBalance();
}

void SlotMachine::refreshBalance()
{
    const double balance = m_balanceManager ? m_balanceManager->currentBalance() : 0.0;
    m_balanceLabel->setText(QString("Balance: $%1").arg(balance, 0, 'f', 2));
}

void SlotMachine::spin()
{
    const double bet = selectedBet();

    if (!m_balanceManager || !m_balanceManager->deductBet(bet)) {
        m_messageLabel->setText("Not enough virtual balance for that bet.");
        return;
    }

    m_pendingWinnings = 0.0;
    setDoubleDownVisible(false);
    m_spinButton->setEnabled(false);
    m_betSelector->setEnabled(false);
    m_messageLabel->setText("Spinning...");
    refreshBalance();
    emit balanceChanged();

    m_animationTicks = 0;
    m_spinTimer->start();
}

void SlotMachine::animateSpin()
{
    m_slotOne->setText(randomSymbol());
    m_slotTwo->setText(randomSymbol());
    m_slotThree->setText(randomSymbol());

    ++m_animationTicks;
    if (m_animationTicks < 12) {
        return;
    }

    m_spinTimer->stop();

    const QStringList result = {randomSymbol(), randomSymbol(), randomSymbol()};
    finishSpin(result);
}

void SlotMachine::finishSpin(const QStringList& result)
{
    m_slotOne->setText(result.at(0));
    m_slotTwo->setText(result.at(1));
    m_slotThree->setText(result.at(2));

    const double bet = selectedBet();
    m_pendingWinnings = calculatePayout(result, bet);

    if (m_pendingWinnings > 0.0) {
        m_balanceManager->addWinnings(m_pendingWinnings);
        refreshBalance();
        emit balanceChanged();

        m_messageLabel->setText(QString("You won $%1. It was added to your balance.")
                                    .arg(m_pendingWinnings, 0, 'f', 2));
        setDoubleDownVisible(true);
        m_spinButton->setEnabled(false);
        m_betSelector->setEnabled(false);
        return;
    } else {
        m_messageLabel->setText("No win this spin. Try again.");
    }

    m_spinButton->setEnabled(true);
    m_betSelector->setEnabled(true);
}

void SlotMachine::doubleDown()
{
    if (!m_balanceManager || m_pendingWinnings <= 0.0) {
        return;
    }

    const double wager = m_pendingWinnings;
    if (!m_balanceManager->deductBet(wager)) {
        m_messageLabel->setText("Not enough virtual balance to double down.");
        return;
    }

    std::uniform_int_distribution<int> coinFlip(0, 1);
    const bool doubled = coinFlip(m_rng) == 1;

    if (doubled) {
        const double doubledWinnings = wager * 2.0;
        m_balanceManager->addWinnings(doubledWinnings);
        m_messageLabel->setText(QString("Double Down success. Total win: $%1.")
                                    .arg(doubledWinnings, 0, 'f', 2));
    } else {
        m_messageLabel->setText("Double Down missed. You lost that round's winnings.");
    }

    m_pendingWinnings = 0.0;
    setDoubleDownVisible(false);
    m_spinButton->setEnabled(true);
    m_betSelector->setEnabled(true);
    refreshBalance();
    emit balanceChanged();
}

void SlotMachine::continueAfterWin()
{
    if (m_pendingWinnings <= 0.0) {
        return;
    }

    m_messageLabel->setText("Winnings are already in your balance. Spin again.");
    m_pendingWinnings = 0.0;
    setDoubleDownVisible(false);
    m_spinButton->setEnabled(true);
    m_betSelector->setEnabled(true);
}

void SlotMachine::returnToMenu()
{
    if (m_pendingWinnings > 0.0) {
        m_pendingWinnings = 0.0;
        setDoubleDownVisible(false);
        m_spinButton->setEnabled(true);
        m_betSelector->setEnabled(true);
    }

    emit backToMenuRequested();
}

QString SlotMachine::randomSymbol()
{
    const QStringList symbols = {"CHERRY", "LEMON", "BELL", "DIAMOND", "SEVEN"};
    std::uniform_int_distribution<int> distribution(0, symbols.size() - 1);
    return symbols.at(distribution(m_rng));
}

double SlotMachine::selectedBet() const
{
    return m_betSelector->currentData().toDouble();
}

double SlotMachine::calculatePayout(const QStringList& result, double bet) const
{
    const bool threeMatch = result.at(0) == result.at(1) && result.at(1) == result.at(2);
    const bool twoMatch = result.at(0) == result.at(1) || result.at(0) == result.at(2) || result.at(1) == result.at(2);

    if (threeMatch && result.at(0) == "SEVEN") {
        return bet * 10.0;
    }

    if (threeMatch) {
        return bet * 5.0;
    }

    if (twoMatch) {
        return bet * 1.5;
    }

    return 0.0;
}

void SlotMachine::setDoubleDownVisible(bool visible)
{
    m_doubleDownButton->setVisible(visible);
    m_keepWinningsButton->setVisible(visible);
}
