#pragma once

#include "BalanceManager.h"
#include "GameScreen.h"

#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QStringList>
#include <QTimer>
#include <random>

class SlotMachine : public GameScreen {
    Q_OBJECT

public:
    explicit SlotMachine(BalanceManager* balanceManager, QWidget* parent = nullptr);
    void refreshBalance();

private slots:
    void spin();
    void animateSpin();
    void doubleDown();
    void continueAfterWin();
    void returnToMenu();

private:
    QString randomSymbol();
    double selectedBet() const;
    double calculatePayout(const QStringList& result, double bet) const;
    void setDoubleDownVisible(bool visible);
    void finishSpin(const QStringList& result);

    BalanceManager* m_balanceManager = nullptr;
    QLabel* m_balanceLabel = nullptr;
    QLabel* m_messageLabel = nullptr;
    QLabel* m_slotOne = nullptr;
    QLabel* m_slotTwo = nullptr;
    QLabel* m_slotThree = nullptr;
    QComboBox* m_betSelector = nullptr;
    QPushButton* m_spinButton = nullptr;
    QPushButton* m_doubleDownButton = nullptr;
    QPushButton* m_keepWinningsButton = nullptr;
    QTimer* m_spinTimer = nullptr;

    std::mt19937 m_rng;
    int m_animationTicks = 0;
    double m_pendingWinnings = 0.0;
};
