//Interface file reviewdata.h
#ifndef REVIEWDATA_H
#define REVIEWDATA_H
#include <QWidget>
#include <QString>
#include <QVector>
#include <QDebug>
#include <QDate>

class QLineEdit;
class QTextEdit;
class QPushButton;
class QDateEdit;
class QCheckBox;

struct UserData
{
    QString name;
    QDate date;
    bool isRecommended;
};

class ReviewData : public QWidget
{
    Q_OBJECT
public:
    explicit ReviewData(QWidget *parent = nullptr);
    void addUserData(const QString& name, const QDate& date, bool is_recommended);
private slots:
    void processInput();
    void processDisplay();
private:
    void setupGUI();
    //GUI Components
    QLineEdit *editInput;
    QTextEdit *textInput;
    QDateEdit *dateInput;
    QPushButton *addButton;
    QPushButton *displayButton;
    QCheckBox *checkBoxInput;
    //Vector
    QVector<UserData> userDataList;
};
#endif // REVIEWDATA_H
