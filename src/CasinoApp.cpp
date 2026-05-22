#include "CasinoApp.h"

#include "AppStyles.h"

#include <QApplication>

CasinoApp::CasinoApp(QWidget* parent)
    : QMainWindow(parent),
      m_balanceManager(&m_currentUser)
{
    setWindowTitle("Aryan Casino");
    resize(900, 620);

    qApp->setStyleSheet(AppStyles::globalStyle());

    m_stack = new QStackedWidget(this);
    setCentralWidget(m_stack);

    m_loginScreen = new LoginScreen(this);
    m_mainMenu = new MainMenu(&m_balanceManager, this);
    m_slotMachine = new SlotMachine(&m_balanceManager, this);
    m_settingsScreen = new SettingsScreen(this);

    m_stack->addWidget(m_loginScreen);
    m_stack->addWidget(m_mainMenu);
    m_stack->addWidget(m_slotMachine);
    m_stack->addWidget(m_settingsScreen);

    connect(m_loginScreen, &LoginScreen::loginRequested, this, &CasinoApp::handleLogin);
    connect(m_mainMenu, &MainMenu::addBalanceRequested, this, &CasinoApp::addBalance);
    connect(m_mainMenu, &MainMenu::slotMachineRequested, this, &CasinoApp::showSlotMachine);
    connect(m_mainMenu, &MainMenu::settingsRequested, this, &CasinoApp::showSettings);
    connect(m_mainMenu, &MainMenu::signOutRequested, this, &CasinoApp::signOut);
    connect(m_slotMachine, &SlotMachine::backToMenuRequested, this, &CasinoApp::showMainMenu);
    connect(m_slotMachine, &SlotMachine::balanceChanged, this, &CasinoApp::refreshBalances);
    connect(m_settingsScreen, &SettingsScreen::backRequested, this, &CasinoApp::showMainMenu);

    m_stack->setCurrentWidget(m_loginScreen);
}

void CasinoApp::handleLogin(const QString& username, const QString& password)
{
    User loggedInUser;

    if (!m_authManager.login(username, password, loggedInUser)) {
        m_loginScreen->showLoginError("Invalid username or password.");
        return;
    }

    m_currentUser = loggedInUser;
    m_balanceManager.setUser(&m_currentUser);
    refreshBalances();
    showMainMenu();
}

void CasinoApp::showMainMenu()
{
    refreshBalances();
    m_stack->setCurrentWidget(m_mainMenu);
}

void CasinoApp::showSlotMachine()
{
    refreshBalances();
    m_stack->setCurrentWidget(m_slotMachine);
}

void CasinoApp::showSettings()
{
    m_stack->setCurrentWidget(m_settingsScreen);
}

void CasinoApp::addBalance()
{
    m_balanceManager.addBalance(10.0);
    refreshBalances();
}

void CasinoApp::signOut()
{
    m_currentUser = User();
    m_balanceManager.setUser(&m_currentUser);
    m_loginScreen->clearForm();
    refreshBalances();
    m_stack->setCurrentWidget(m_loginScreen);
}

void CasinoApp::refreshBalances()
{
    m_mainMenu->refreshBalance();
    m_slotMachine->refreshBalance();
}
