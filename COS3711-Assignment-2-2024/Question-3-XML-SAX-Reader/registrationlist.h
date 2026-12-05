//Interface file registrationlist.h
#include "person.h"
#include "registration.h"
#include "guestregistration.h"
#include "studentregistration.h"
#include "registrationlistwriter.h"
#include "registrationlistreader.h"
#ifndef REGISTRATIONLIST_H
#define REGISTRATIONLIST_H
#include <QModelIndexList>
#include <QDoubleSpinBox>
#include <QStandardItem>
#include <QFileDialog>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMainWindow>
#include <QHeaderView>
#include <QTableView>
#include <QTextEdit>
#include <QDateEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QString>
#include <QWidget>
#include <QDialog>
#include <QtCore>
#include <QLabel>
#include <QDate>
#include <QList>
#include <QtGui>
QT_BEGIN_NAMESPACE
namespace Ui { class RegistrationList; }
QT_END_NAMESPACE
class RegistrationList : public QMainWindow
{
    Q_OBJECT
public:
    RegistrationList(QWidget *parent = nullptr);
    ~RegistrationList();
    bool addRegistration(Registration* r);
    bool isRegistered(const QString& name) const;
    double totalFee(const QString& type) const;
    int totalRegistrations(const QString& affiliation) const;
    void finalizeRegistration(QDialog *dialog, QTextEdit *nameInput,
                            QTextEdit *affiliationInput, QTextEdit *emailInput,
                            QTextEdit *qualificationInput, QComboBox *comboBox);
    void addData(Registration* r);
    void filterList();
    void processInput();
    void setGUI();
    void saveToFile();
    void loadFromFile();
private:
    Ui::RegistrationList *ui;
    QList<Registration*> m_AttendeeList;
    QStandardItemModel *model;
    QTableView *tableView;
    QTextEdit *nameInput, *affiliationInput;
    QPushButton *addButton, *filterButton, *saveButton, *loadButton;
    QDoubleSpinBox *totalCostDisplay;
    QDateEdit *dateInput;
    QComboBox *typeInput;
};
#endif // REGISTRATIONLIST_H


