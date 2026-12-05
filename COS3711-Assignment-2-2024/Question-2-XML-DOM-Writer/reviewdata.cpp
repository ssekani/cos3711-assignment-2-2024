//Implementation file reviewdata.cpp
#include "reviewdata.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QCheckBox>
#include <QLineEdit>
#include <QDateEdit>
#include <QTextEdit>
#include <QLabel>
#include <QDebug>

ReviewData::ReviewData(QWidget *parent)
    : QWidget{parent},
    editInput(new QLineEdit),
    textInput(new QTextEdit),
    addButton(new QPushButton("Add")),
    displayButton(new QPushButton("Display")),
    checkBoxInput(new QCheckBox("I recommend this software.", this)),
    dateInput(new QDateEdit(QDate::currentDate(), this))
{
    //setupGUI
    setupGUI();
    setWindowTitle("Software Review");
    setFixedSize(280,236);
    //connect button
    connect(addButton, &QPushButton::clicked, this, &ReviewData::processInput);
    connect(displayButton, &QPushButton::clicked, this, &ReviewData::processDisplay);
}

void ReviewData::processInput()
{
    QString name = textInput->toPlainText();
    QDate date = dateInput->date();
    bool is_recommended = checkBoxInput->isChecked();
    //add to container
    userDataList.append({name, date, is_recommended});
}

void ReviewData::processDisplay()
{
    int count = 1;
    qDebug() << "==================================================="
             << "\n---------------------------------------------------";
    for (const auto& userData : userDataList) {
        qDebug() << "Processing review #" << count;
        qDebug() << "Software Name: " << userData.name;
        qDebug() << "Review Date: " << userData.date.toString();
        qDebug() << "Recommended: " << (userData.isRecommended ? "Yes" : "No");
        qDebug() << "---------------------------------------------------";
        count++;
    }
    qDebug() << "===================================================";
}

void ReviewData::setupGUI()
{
    QVBoxLayout *layout(new QVBoxLayout(this));
    QLabel *labelInput(new QLabel("Enter software name"));
    QLabel *labelInput2(new QLabel("Enter Date"));
    layout->addWidget(labelInput);
    layout->addWidget(textInput);
    layout->addSpacing(10);
    layout->addWidget(labelInput2);
    layout->addWidget(dateInput);
    layout->addSpacing(10);
    layout->addWidget(checkBoxInput);
    layout->addSpacing(10);
    layout->addWidget(addButton);
    layout->addWidget(displayButton);
}
