//Interface file guestregistration.h
#include "registration.h"
#ifndef GUESTREGISTRATION_H
#define GUESTREGISTRATION_H
class GuestRegistration : public Registration
{
public:
    GuestRegistration(Person a, QString q);
    double calculateFee() const override;
    QString toString() const override;
private:
    QString m_Category;
};
#endif // GUESTREGISTRATION_H
