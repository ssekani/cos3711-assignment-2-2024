//Interface file registrationlistreader.h
#ifndef REGISTRATIONLISTREADER_H
#define REGISTRATIONLISTREADER_H
#include <QString>
#include <QFile>
#include <QXmlStreamReader>
#include <QList>
#include "registration.h"
#include "guestregistration.h"
#include "studentregistration.h"

class RegistrationListReader
{
public:
    RegistrationListReader();
    QList<Registration*> readFile(const QString &fileName);

private:
    void parseRegistration();
    void parseGuestRegistration();
    void parseStudentRegistration();

    QXmlStreamReader xml;
    QList<Registration*> m_registrationList;
};

#endif // REGISTRATIONLISTREADER_H
