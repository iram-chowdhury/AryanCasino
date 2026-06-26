#pragma once

#include "BalanceManager.h"

#include <QLabel>
#include <QWidget>

class MainMenu : public QWidget {
    Q_OBJECT

public:
    explicit MainMenu(BalanceManager* balanceManager, QWidget* parent = nullptr);
    void refreshBalance();

signals:
    void addBalanceRequested();
    void slotMachineRequested();
    void blackjackRequested();
    void settingsRequested();
    void signOutRequested();

private:
    BalanceManager* m_balanceManager = nullptr;
    QLabel* m_balanceLabel = nullptr;
};
