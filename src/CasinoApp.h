#pragma once

#include "AuthManager.h"
#include "BlackjackGame.h"
#include "BalanceManager.h"
#include "LoginScreen.h"
#include "MainMenu.h"
#include "SettingsScreen.h"
#include "SlotMachine.h"
#include "User.h"

#include <QMainWindow>
#include <QStackedWidget>

class CasinoApp : public QMainWindow {
    Q_OBJECT

public:
    explicit CasinoApp(QWidget* parent = nullptr);

private slots:
    void handleLogin(const QString& username, const QString& password);
    void handleRegistration(const QString& username, const QString& password);
    void showMainMenu();
    void showSlotMachine();
    void showBlackjack();
    void showSettings();
    void addBalance();
    void signOut();
    void handleBalanceChanged();
    void refreshBalances();

private:
    AuthManager m_authManager;
    User m_currentUser;
    BalanceManager m_balanceManager;

    QStackedWidget* m_stack = nullptr;
    LoginScreen* m_loginScreen = nullptr;
    MainMenu* m_mainMenu = nullptr;
    SlotMachine* m_slotMachine = nullptr;
    BlackjackGame* m_blackjackGame = nullptr;
    SettingsScreen* m_settingsScreen = nullptr;
};
