#include "CasinoApp.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    CasinoApp casinoApp;
    casinoApp.show();

    return app.exec();
}
