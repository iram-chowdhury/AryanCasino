#pragma once

#include "BalanceManager.h"
#include "GameScreen.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QString>
#include <QStringList>
#include <QVector>
#include <random>

class BlackjackGame : public GameScreen {
    Q_OBJECT

public:
    explicit BlackjackGame(BalanceManager* balanceManager, QWidget* parent = nullptr);
    void refreshBalance();

private slots:
    void deal();
    void hit();
    void stand();

private:
    struct Card {
        QString rank;
        QString suit;
        int value = 0;
    };

    void resetDeck();
    Card drawCard();
    QLabel* createCardWidget(const Card& card) const;
    QLabel* createHiddenCardWidget() const;
    QString suitSymbol(const QString& suit) const;
    bool isRedSuit(const QString& suit) const;
    void clearHandLayout(QHBoxLayout* layout);
    void renderHand(QHBoxLayout* layout, const QVector<Card>& hand, bool hideFirstCard = false);
    int handValue(const QVector<Card>& hand) const;
    double selectedBet() const;
    void updateHands(bool hideDealerCard);
    void setRoundActive(bool active);
    void finishRound(const QString& message, double payout);

    BalanceManager* m_balanceManager = nullptr;
    QLabel* m_balanceLabel = nullptr;
    QLabel* m_dealerScoreLabel = nullptr;
    QLabel* m_playerScoreLabel = nullptr;
    QLabel* m_messageLabel = nullptr;
    QHBoxLayout* m_dealerHandLayout = nullptr;
    QHBoxLayout* m_playerHandLayout = nullptr;
    QComboBox* m_betSelector = nullptr;
    QPushButton* m_dealButton = nullptr;
    QPushButton* m_hitButton = nullptr;
    QPushButton* m_standButton = nullptr;

    QVector<Card> m_deck;
    QVector<Card> m_playerHand;
    QVector<Card> m_dealerHand;
    std::mt19937 m_rng;
    double m_currentBet = 0.0;
};
