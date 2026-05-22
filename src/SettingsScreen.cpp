#include "SettingsScreen.h"

#include <QCheckBox>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

SettingsScreen::SettingsScreen(QWidget* parent)
    : QWidget(parent)
{
    auto* title = new QLabel("Settings");
    title->setObjectName("TitleLabel");
    title->setAlignment(Qt::AlignCenter);

    auto* optionsGroup = new QGroupBox("Future Options");
    auto* soundToggle = new QCheckBox("Sound effects");
    auto* animationToggle = new QCheckBox("Enhanced animations");
    auto* accountSyncToggle = new QCheckBox("Online account sync");
    soundToggle->setChecked(true);

    auto* groupLayout = new QVBoxLayout(optionsGroup);
    groupLayout->addWidget(soundToggle);
    groupLayout->addWidget(animationToggle);
    groupLayout->addWidget(accountSyncToggle);

    auto* note = new QLabel("These options are placeholders for future versions.");
    note->setObjectName("SubtitleLabel");
    note->setAlignment(Qt::AlignCenter);

    auto* backButton = new QPushButton("Back");

    auto* panel = new QWidget();
    panel->setMaximumWidth(440);
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setSpacing(18);
    panelLayout->addWidget(title);
    panelLayout->addWidget(optionsGroup);
    panelLayout->addWidget(note);
    panelLayout->addWidget(backButton);

    auto* pageLayout = new QHBoxLayout(this);
    pageLayout->addStretch();
    pageLayout->addWidget(panel);
    pageLayout->addStretch();

    connect(backButton, &QPushButton::clicked, this, &SettingsScreen::backRequested);
}
