#pragma once

#include <QString>

namespace AppStyles {

inline QString globalStyle()
{
    return R"(
        QWidget {
            background-color: #121212;
            color: #f5f5f5;
            font-family: Segoe UI, Arial, sans-serif;
            font-size: 15px;
        }

        QLabel#TitleLabel {
            color: #f5c542;
            font-size: 38px;
            font-weight: 800;
        }

        QLabel#SubtitleLabel {
            color: #cfcfcf;
            font-size: 16px;
        }

        QLabel#BalanceLabel {
            color: #7CFFB2;
            font-size: 18px;
            font-weight: 700;
        }

        QLabel#MessageLabel {
            color: #f1d27a;
            font-size: 16px;
        }

        QLabel#SlotSymbol {
            background-color: #1f1f1f;
            border: 2px solid #f5c542;
            border-radius: 8px;
            color: #ffffff;
            font-size: 30px;
            font-weight: 800;
            padding: 22px;
            min-width: 100px;
        }

        QWidget#CardHandArea {
            background-color: #1f1f1f;
            border: 2px solid #2f7d4f;
            border-radius: 8px;
            padding: 18px;
            min-height: 112px;
        }

        QLabel#RedPlayingCard,
        QLabel#BlackPlayingCard,
        QLabel#HiddenPlayingCard,
        QLabel#EmptyPlayingCard {
            background-color: #f8f8f2;
            border: 2px solid #ded8c9;
            border-radius: 8px;
            font-size: 26px;
            font-weight: 800;
            padding: 6px;
        }

        QLabel#RedPlayingCard {
            color: #b51f2a;
        }

        QLabel#BlackPlayingCard {
            color: #151515;
        }

        QLabel#HiddenPlayingCard {
            background-color: #7b1730;
            border-color: #f5c542;
            color: #f5c542;
        }

        QLabel#EmptyPlayingCard {
            background-color: #242424;
            border-color: #444444;
            color: #777777;
        }

        QPushButton {
            background-color: #2b2b2b;
            border: 1px solid #444444;
            border-radius: 8px;
            color: #f5f5f5;
            font-size: 16px;
            font-weight: 650;
            padding: 12px 18px;
        }

        QPushButton:hover {
            background-color: #383838;
            border-color: #f5c542;
        }

        QPushButton:pressed {
            background-color: #1d1d1d;
        }

        QPushButton#PrimaryButton {
            background-color: #b8860b;
            border-color: #f5c542;
            color: #111111;
        }

        QPushButton#DangerButton {
            background-color: #672323;
            border-color: #a83a3a;
        }

        QLineEdit, QComboBox {
            background-color: #202020;
            border: 1px solid #4b4b4b;
            border-radius: 6px;
            color: #f5f5f5;
            padding: 9px;
        }

        QGroupBox {
            border: 1px solid #3f3f3f;
            border-radius: 8px;
            margin-top: 12px;
            padding: 16px;
        }

        QGroupBox::title {
            color: #f5c542;
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 5px;
        }
    )";
}

} // namespace AppStyles
