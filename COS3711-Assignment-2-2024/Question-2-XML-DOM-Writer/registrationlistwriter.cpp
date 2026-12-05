//Interface file registrationlistwriter.cpp
#include "registrationlistwriter.h"
#include "registration.h"
#include "studentregistration.h"
#include "guestregistration.h"

bool RegistrationListWriter::writeToFile(const QString &fileName, const QList<Registration*> &registrations)
{
    QDomDocument document;

    QDomElement root = document.createElement("registrationlist");
    document.appendChild(root);

    for (const Registration* reg : registrations)
    {
        QDomElement regElement = document.createElement("registration");
        if (dynamic_cast<const StudentRegistration*>(reg))
            regElement.setAttribute("type", "Student");
        else if (dynamic_cast<const GuestRegistration*>(reg))
            regElement.setAttribute("type", "Guest");
        else
            regElement.setAttribute("type", "Standard");

        QDomElement attendeeElement = document.createElement("attendee");

        QDomElement nameElement = document.createElement("name");
        nameElement.appendChild(document.createTextNode(reg->getAttendee().getName()));
        attendeeElement.appendChild(nameElement);

        QDomElement affiliationElement = document.createElement("affiliation");
        affiliationElement.appendChild(document.createTextNode(reg->getAttendee().getAffiliation()));
        attendeeElement.appendChild(affiliationElement);

        QDomElement emailElement = document.createElement("email");
        emailElement.appendChild(document.createTextNode(reg->getAttendee().getEmail()));
        attendeeElement.appendChild(emailElement);

        regElement.appendChild(attendeeElement);

        QDomElement bookingDateElement = document.createElement("bookingdate");
        bookingDateElement.appendChild(document.createTextNode(reg->getBookingDate().toString(Qt::ISODate)));
        regElement.appendChild(bookingDateElement);

        QDomElement registrationFeeElement = document.createElement("registrationfee");
        registrationFeeElement.appendChild(document.createTextNode(QString::number(reg->calculateFee())));
        regElement.appendChild(registrationFeeElement);

        root.appendChild(regElement);
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream stream(&file);
    stream << document.toString();
    file.close();

    return true;
}

