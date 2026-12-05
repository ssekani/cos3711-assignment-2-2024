//Implementation file registration.cpp
#include "registration.h"

Registration::Registration(Person attendee)
    : m_Attendee(attendee), m_BookingDate(QDate::currentDate())
{

}

Person Registration::getAttendee() const
{
    return m_Attendee;
}

QDate Registration::getBookingDate() const
{
    return m_BookingDate;
}

double Registration::calculateFee() const
{
    return STANDARD_FEE;
}

QString Registration::toString() const
{
    return m_Attendee.toString() + ", " + m_BookingDate.toString() + ", " + QString::number(calculateFee());
}
