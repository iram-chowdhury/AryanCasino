#pragma once

#include <QWidget>

class GameScreen : public QWidget {
    Q_OBJECT

public:
    explicit GameScreen(QWidget* parent = nullptr)
        : QWidget(parent)
    {
    }

signals:
    void backToMenuRequested();
    void balanceChanged();
};
