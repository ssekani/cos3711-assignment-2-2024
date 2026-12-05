//Interface file registrationlistwriter.h
#ifndef REGISTRATIONLISTWRITER_H
#define REGISTRATIONLISTWRITER_H
#include <QDomDocument>
#include <QFile>
#include <QTextStream>
#include "registration.h"
class RegistrationListWriter
{
public:
    static bool writeToFile(const QString &fileName, const QList<Registration*> &registrations);
};
#endif // REGISTRATIONLISTWRITER_H
