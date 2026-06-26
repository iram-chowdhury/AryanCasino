#include "BlackjackGame.h"

#include <QGroupBox>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>
#include <algorithm>

BlackjackGame::BlackjackGame(BalanceManager* balanceManager, QWidget* parent)
    : GameScreen(parent),
      m_balanceManager(balanceManager),
      m_rng(std::random_device{}())
{
    auto* title = new QLabel("Blackjack");
    title->setObjectName("TitleLabel");
    title->setAlignment(Qt::AlignCenter);

    m_balanceLabel = new QLabel();
    m_balanceLabel->setObjectName("BalanceLabel");
    m_balanceLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto* dealerHandWidget = new QWidget();
    dealerHandWidget->setObjectName("CardHandArea");
    m_dealerHandLayout = new QHBoxLayout(dealerHandWidget);
    m_dealerHandLayout->setAlignment(Qt::AlignCenter);
    m_dealerHandLayout->setSpacing(10);

    m_dealerScoreLabel = new QLabel("Dealer: 0");
    m_dealerScoreLabel->setObjectName("SubtitleLabel");
    m_dealerScoreLabel->setAlignment(Qt::AlignCenter);

    auto* dealerBox = new QGroupBox("Dealer");
    auto* dealerLayout = new QVBoxLayout(dealerBox);
    dealerLayout->addWidget(dealerHandWidget);
    dealerLayout->addWidget(m_dealerScoreLabel);

    auto* playerHandWidget = new QWidget();
    playerHandWidget->setObjectName("CardHandArea");
    m_playerHandLayout = new QHBoxLayout(playerHandWidget);
    m_playerHandLayout->setAlignment(Qt::AlignCenter);
    m_playerHandLayout->setSpacing(10);

    m_playerScoreLabel = new QLabel("Player: 0");
    m_playerScoreLabel->setObjectName("SubtitleLabel");
    m_playerScoreLabel->setAlignment(Qt::AlignCenter);

    auto* playerBox = new QGroupBox("Player");
    auto* playerLayout = new QVBoxLayout(playerBox);
    playerLayout->addWidget(playerHandWidget);
    playerLayout->addWidget(m_playerScoreLabel);

    m_betSelector = new QComboBox();
    m_betSelector->addItem("$1.00", 1.0);
    m_betSelector->addItem("$2.00", 2.0);
    m_betSelector->addItem("$5.00", 5.0);
    m_betSelector->addItem("$10.00", 10.0);

    m_dealButton = new QPushButton("Deal");
    m_dealButton->setObjectName("PrimaryButton");
    m_hitButton = new QPushButton("Hit");
    m_standButton = new QPushButton("Stand");

    auto* controlsRow = new QHBoxLayout();
    controlsRow->addWidget(m_betSelector);
    controlsRow->addWidget(m_dealButton);
    controlsRow->addWidget(m_hitButton);
    controlsRow->addWidget(m_standButton);

    m_messageLabel = new QLabel("Choose a bet and deal.");
    m_messageLabel->setObjectName("MessageLabel");
    m_messageLabel->setAlignment(Qt::AlignCenter);
    m_messageLabel->setWordWrap(true);

    auto* backButton = new QPushButton("Back");

    auto* panel = new QWidget();
    panel->setMaximumWidth(680);
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setSpacing(16);
    panelLayout->addWidget(title);
    panelLayout->addWidget(dealerBox);
    panelLayout->addWidget(playerBox);
    panelLayout->addLayout(controlsRow);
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

    connect(m_dealButton, &QPushButton::clicked, this, &BlackjackGame::deal);
    connect(m_hitButton, &QPushButton::clicked, this, &BlackjackGame::hit);
    connect(m_standButton, &QPushButton::clicked, this, &BlackjackGame::stand);
    connect(backButton, &QPushButton::clicked, this, &BlackjackGame::backToMenuRequested);

    resetDeck();
    updateHands(false);
    setRoundActive(false);
    refreshBalance();
}

void BlackjackGame::refreshBalance()
{
    const double balance = m_balanceManager ? m_balanceManager->currentBalance() : 0.0;
    m_balanceLabel->setText(QString("Balance: $%1").arg(balance, 0, 'f', 2));
}

void BlackjackGame::deal()
{
    const double bet = selectedBet();

    if (!m_balanceManager || !m_balanceManager->deductBet(bet)) {
        m_messageLabel->setText("Not enough virtual balance for that bet.");
        return;
    }

    if (m_deck.size() < 15) {
        resetDeck();
    }

    m_currentBet = bet;
    m_playerHand.clear();
    m_dealerHand.clear();
    m_playerHand.append(drawCard());
    m_dealerHand.append(drawCard());
    m_playerHand.append(drawCard());
    m_dealerHand.append(drawCard());

    setRoundActive(true);
    updateHands(true);
    refreshBalance();
    emit balanceChanged();

    const bool playerBlackjack = handValue(m_playerHand) == 21;
    const bool dealerBlackjack = handValue(m_dealerHand) == 21;

    if (playerBlackjack && dealerBlackjack) {
        updateHands(false);
        finishRound("Push. Both hands have blackjack.", m_currentBet);
    } else if (playerBlackjack) {
        updateHands(false);
        finishRound("Blackjack! You win 3:2.", m_currentBet * 2.5);
    } else if (dealerBlackjack) {
        updateHands(false);
        finishRound("Dealer has blackjack. You lose.", 0.0);
    } else {
        m_messageLabel->setText("Hit or stand.");
    }
}

void BlackjackGame::hit()
{
    m_playerHand.append(drawCard());
    updateHands(true);

    const int playerValue = handValue(m_playerHand);
    if (playerValue > 21) {
        updateHands(false);
        finishRound("Bust. You lose.", 0.0);
    } else if (playerValue == 21) {
        stand();
    }
}

void BlackjackGame::stand()
{
    while (handValue(m_dealerHand) < 17) {
        m_dealerHand.append(drawCard());
    }

    updateHands(false);

    const int playerValue = handValue(m_playerHand);
    const int dealerValue = handValue(m_dealerHand);

    if (dealerValue > 21) {
        finishRound("Dealer busts. You win.", m_currentBet * 2.0);
    } else if (playerValue > dealerValue) {
        finishRound("You beat the dealer.", m_currentBet * 2.0);
    } else if (playerValue == dealerValue) {
        finishRound("Push. Your bet is returned.", m_currentBet);
    } else {
        finishRound("Dealer wins.", 0.0);
    }
}

void BlackjackGame::resetDeck()
{
    m_deck.clear();

    const QStringList suits = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const QStringList ranks = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};

    for (const QString& suit : suits) {
        for (const QString& rank : ranks) {
            Card card;
            card.rank = rank;
            card.suit = suit;
            card.value = rank == "A" ? 11 : (rank == "J" || rank == "Q" || rank == "K" ? 10 : rank.toInt());
            m_deck.append(card);
        }
    }

    std::shuffle(m_deck.begin(), m_deck.end(), m_rng);
}

BlackjackGame::Card BlackjackGame::drawCard()
{
    if (m_deck.isEmpty()) {
        resetDeck();
    }

    const Card card = m_deck.takeLast();
    return card;
}

QLabel* BlackjackGame::createCardWidget(const Card& card) const
{
    auto* cardLabel = new QLabel(QString("%1\n%2").arg(card.rank, suitSymbol(card.suit)));
    cardLabel->setObjectName(isRedSuit(card.suit) ? "RedPlayingCard" : "BlackPlayingCard");
    cardLabel->setAlignment(Qt::AlignCenter);
    cardLabel->setFixedSize(74, 104);
    return cardLabel;
}

QLabel* BlackjackGame::createHiddenCardWidget() const
{
    auto* cardLabel = new QLabel("?");
    cardLabel->setObjectName("HiddenPlayingCard");
    cardLabel->setAlignment(Qt::AlignCenter);
    cardLabel->setFixedSize(74, 104);
    return cardLabel;
}

QString BlackjackGame::suitSymbol(const QString& suit) const
{
    if (suit == "Hearts") {
        return QString::fromUtf8("♥");
    }

    if (suit == "Diamonds") {
        return QString::fromUtf8("♦");
    }

    if (suit == "Clubs") {
        return QString::fromUtf8("♣");
    }

    return QString::fromUtf8("♠");
}

bool BlackjackGame::isRedSuit(const QString& suit) const
{
    return suit == "Hearts" || suit == "Diamonds";
}

void BlackjackGame::clearHandLayout(QHBoxLayout* layout)
{
    while (QLayoutItem* item = layout->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            widget->deleteLater();
        }
        delete item;
    }
}

void BlackjackGame::renderHand(QHBoxLayout* layout, const QVector<Card>& hand, bool hideFirstCard)
{
    clearHandLayout(layout);

    if (hand.isEmpty()) {
        auto* emptyCard = new QLabel("-");
        emptyCard->setObjectName("EmptyPlayingCard");
        emptyCard->setAlignment(Qt::AlignCenter);
        emptyCard->setFixedSize(74, 104);
        layout->addWidget(emptyCard);
        return;
    }

    for (int i = 0; i < hand.size(); ++i) {
        layout->addWidget(hideFirstCard && i == 0 ? createHiddenCardWidget() : createCardWidget(hand.at(i)));
    }
}

int BlackjackGame::handValue(const QVector<Card>& hand) const
{
    int total = 0;
    int aces = 0;

    for (const Card& card : hand) {
        total += card.value;
        if (card.rank == "A") {
            ++aces;
        }
    }

    while (total > 21 && aces > 0) {
        total -= 10;
        --aces;
    }

    return total;
}

double BlackjackGame::selectedBet() const
{
    return m_betSelector->currentData().toDouble();
}

void BlackjackGame::updateHands(bool hideDealerCard)
{
    renderHand(m_dealerHandLayout, m_dealerHand, hideDealerCard);
    renderHand(m_playerHandLayout, m_playerHand);

    if (hideDealerCard) {
        m_dealerScoreLabel->setText("Dealer: ?");
    } else {
        m_dealerScoreLabel->setText(QString("Dealer: %1").arg(handValue(m_dealerHand)));
    }

    m_playerScoreLabel->setText(QString("Player: %1").arg(handValue(m_playerHand)));
}

void BlackjackGame::setRoundActive(bool active)
{
    m_betSelector->setEnabled(!active);
    m_dealButton->setEnabled(!active);
    m_hitButton->setEnabled(active);
    m_standButton->setEnabled(active);
}

void BlackjackGame::finishRound(const QString& message, double payout)
{
    if (m_balanceManager && payout > 0.0) {
        m_balanceManager->addWinnings(payout);
    }

    m_messageLabel->setText(message);
    m_currentBet = 0.0;
    setRoundActive(false);
    refreshBalance();
    emit balanceChanged();
}
