//Application file main.cpp
#include "registrationlist.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    RegistrationList w;
    w.show();
    return a.exec();
}
