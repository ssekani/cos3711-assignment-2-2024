//Interface file studentregistration.h
#include "registration.h"
#ifndef STUDENTREGISTRATION_H
#define STUDENTREGISTRATION_H
class StudentRegistration : public Registration
{
public:
    StudentRegistration(Person a, QString q);
    double calculateFee() const override;
    QString toString() const override;
private:
    QString m_Qualification;
};
#endif // STUDENTREGISTRATION_H
