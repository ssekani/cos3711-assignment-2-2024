//Interface file registration.h
#include "person.h"
#ifndef REGISTRATION_H
#define REGISTRATION_H
#include <QDate>
class Registration
{
public:
    static constexpr double STANDARD_FEE = 100.0;
private:
    Person m_Attendee;
    QDate m_BookingDate;
public:
    Registration(Person attendee);
    Person getAttendee() const;
    QDate getBookingDate() const;
    virtual double calculateFee() const;
    virtual QString toString() const;
};
#endif // REGISTRATION_H
