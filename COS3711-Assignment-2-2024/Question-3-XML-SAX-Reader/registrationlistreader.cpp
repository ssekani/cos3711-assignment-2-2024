//Implementation file registrationlistreader.cpp
#include "registrationlistreader.h"
#include "person.h"

RegistrationListReader::RegistrationListReader() {}

QList<Registration*> RegistrationListReader::readFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QList<Registration*>();
    }

    xml.setDevice(&file);

    if (xml.readNextStartElement()) {
        if (xml.name() == QString("Registrations")) {
            while (xml.readNextStartElement()) {
                if (xml.name() == QString("Registration")) {
                    parseRegistration();
                } else if (xml.name() == QString("GuestRegistration")) {
                    parseGuestRegistration();
                } else if (xml.name() == QString("StudentRegistration")) {
                    parseStudentRegistration();
                } else {
                    xml.skipCurrentElement();
                }
            }
        } else {
            xml.raiseError(QObject::tr("The file is not an XML file"));
        }
    }

    file.close();
    return m_registrationList;
}

void RegistrationListReader::parseRegistration()
{
    QString name, affiliation, email;
    while (xml.readNextStartElement()) {
        if (xml.name() == QString("Name")) {
            name = xml.readElementText();
        } else if (xml.name() == QString("Affiliation")) {
            affiliation = xml.readElementText();
        } else if (xml.name() == QString("Email")) {
            email = xml.readElementText();
        } else {
            xml.skipCurrentElement();
        }
    }
    Person person(name, affiliation, email);
    Registration *registration = new Registration(person);
    m_registrationList.append(registration);
}

void RegistrationListReader::parseGuestRegistration()
{
    QString name, affiliation, email, qualification;
    while (xml.readNextStartElement()) {
        if (xml.name() == QString("Name")) {
            name = xml.readElementText();
        } else if (xml.name() == QString("Affiliation")) {
            affiliation = xml.readElementText();
        } else if (xml.name() == QString("Email")) {
            email = xml.readElementText();
        } else if (xml.name() == QString("Qualification")) {
            qualification = xml.readElementText();
        } else {
            xml.skipCurrentElement();
        }
    }
    Person person(name, affiliation, email);
    GuestRegistration *registration = new GuestRegistration(person, qualification);
    m_registrationList.append(registration);
}

void RegistrationListReader::parseStudentRegistration()
{
    QString name, affiliation, email, qualification;
    while (xml.readNextStartElement()) {
        if (xml.name() == QString("Name"))
        {
            name = xml.readElementText();
        }
        else if (xml.name() == QString("Affiliation"))
        {
            affiliation = xml.readElementText();
        }
        else if (xml.name() == QString("Email"))
        {
            email = xml.readElementText();
        }
        else if (xml.name() == QString("Qualification"))
        {
            qualification = xml.readElementText();
        }
        else
        {
            xml.skipCurrentElement();
        }
    }
    Person person(name, affiliation, email);
    StudentRegistration *registration = new StudentRegistration(person, qualification);
    m_registrationList.append(registration);
}
