//Implementation file registrationlist.cpp
#include "registrationlist.h"
#include "./ui_registrationlist.h"

RegistrationList::RegistrationList(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::RegistrationList)
    , addButton(new QPushButton("Add"))
    , saveButton(new QPushButton("Save"))
    , filterButton(new QPushButton("Filter"))
    , loadButton(new QPushButton("Load"))
    , nameInput(new QTextEdit(this))
    , affiliationInput(new QTextEdit(this))
    , totalCostDisplay(new QDoubleSpinBox(this))
    , dateInput(new QDateEdit(this))
    , typeInput(new QComboBox(this))
    , tableView(new QTableView(this))
{
    ui->setupUi(this);
    model = new QStandardItemModel(0, 5, this);
    model->setHorizontalHeaderLabels(QStringList() << "Name" << "Institutuion" << "Fee (R)" << "Date" << "Email");
    dateInput->setDisplayFormat("dd-MM-yyyy");
    dateInput->setDate(QDate::currentDate());
    typeInput->addItem("All");
    typeInput->addItem("Standard");
    typeInput->addItem("Guest");
    typeInput->addItem("Student");
    totalCostDisplay->setReadOnly(true);
    setGUI();
    connect(addButton, &QPushButton::clicked, this, &RegistrationList::processInput);
    connect(filterButton, &QPushButton::clicked, this, &RegistrationList::filterList);
    connect(saveButton, &QPushButton::clicked, this, &RegistrationList::saveToFile);
    connect(loadButton, &QPushButton::clicked, this, &RegistrationList::loadFromFile);
}

bool RegistrationList::addRegistration(Registration *r)
{
    for (auto c : m_AttendeeList)
    {
        if (c->getAttendee().getEmail() == r->getAttendee().getEmail() && c->getAttendee().getName() == r->getAttendee().getName())
        {
            return false;
        }
    }
    m_AttendeeList.append(r);
    addData(r);
    return true;
}

bool RegistrationList::isRegistered(const QString &n) const
{
    for (auto c : m_AttendeeList)
    {
        if (c->getAttendee().getName() == n)
        {
            return true;
        }
    }
    return false;
}

double RegistrationList::totalFee(const QString &t) const
{
    double total = 0.0;
    for (auto c : m_AttendeeList)
    {
        if (t == "All" ||
            (t == "Standard" && dynamic_cast<Registration*>(c) && !dynamic_cast<StudentRegistration*>(c) && !dynamic_cast<GuestRegistration*>(c)) ||
            (t == "Student" && dynamic_cast<StudentRegistration*>(c)) ||
            (t == "Guest" && dynamic_cast<GuestRegistration*>(c)))
        {
            total += c->calculateFee();
        }
    }
    return total;
}

int RegistrationList::totalRegistrations(const QString &a) const
{
    int count = 0;
    for (auto c : m_AttendeeList)
    {
        if (c->getAttendee().getAffiliation() == a)
        {
            count++;
        }
    }
    return count;
}

void RegistrationList::processInput()
{
    QDialog dialog;
    dialog.setWindowTitle("Insert Information");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *nameLabel = new QLabel("\nInsert name:");
    QLabel *affiliationLabel = new QLabel("\nInsert affiliation:");
    QLabel *emailLabel = new QLabel("\nInsert email:");
    QLabel *typeLabel = new QLabel("Select type of registration:");
    QTextEdit *nameInput = new QTextEdit(&dialog);
    QTextEdit *affiliationInput = new QTextEdit(&dialog);
    QTextEdit *emailInput = new QTextEdit(&dialog);
    QComboBox *comboBox = new QComboBox(&dialog);
    QLabel *qualificationLabel = new QLabel("\nEnter Qualification/Category:");
    QTextEdit *qualificationInput = new QTextEdit(&dialog);
    QPushButton *registerButton = new QPushButton("Register", &dialog);
    comboBox->addItem("Standard");
    comboBox->addItem("Guest");
    comboBox->addItem("Student");
    layout->addWidget(typeLabel);
    layout->addWidget(comboBox);
    layout->addWidget(nameLabel);
    layout->addWidget(nameInput);
    layout->addWidget(affiliationLabel);
    layout->addWidget(affiliationInput);
    layout->addWidget(emailLabel);
    layout->addWidget(emailInput);
    layout->addWidget(qualificationLabel);
    layout->addWidget(qualificationInput);
    layout->addWidget(registerButton);
    nameInput->setFixedSize(300, 26);
    affiliationInput->setFixedSize(300, 26);
    emailInput->setFixedSize(300, 26);
    qualificationInput->setFixedSize(300, 26);
    connect(registerButton, &QPushButton::clicked, [=, &dialog](){
        finalizeRegistration(&dialog, nameInput, affiliationInput, emailInput, qualificationInput, comboBox);
    });
    dialog.setLayout(layout);
    dialog.exec();
}

void RegistrationList::finalizeRegistration(QDialog *dialog, QTextEdit *nameInput,
                                            QTextEdit *affiliationInput, QTextEdit *emailInput,
                                            QTextEdit *qualificationInput, QComboBox *comboBox)
{
    QString email = emailInput->toPlainText();
    QString name = nameInput->toPlainText();
    QString affiliation = affiliationInput->toPlainText();
    QString qualification = qualificationInput->toPlainText();
    QString regType = comboBox->currentText();
    bool found = false;
    for (auto r : m_AttendeeList)
    {
        if (r->getAttendee().getName() == name)
        {
            if (r->getAttendee().getEmail() == email )
            {
                found = true;
                break;
            }
        }
    }
    if (found)
    {
        QMessageBox::warning(dialog, "Error", "This profile is already registered.");
    }
    else
    {
        Person newPerson(name, affiliation, email);
        Registration* newRegistration = nullptr;

        if (regType == "Standard")
        {
            newRegistration = new Registration(newPerson);
        }
        else if (regType == "Guest")
        {
            newRegistration = new GuestRegistration(newPerson, qualification);
        }
        else if (regType == "Student")
        {
            newRegistration = new StudentRegistration(newPerson, qualification);
        }
        if (newRegistration)
        {
            if (addRegistration(newRegistration))
            {
                QMessageBox::information(dialog, "Registration", "New registration added successfully.");
            }
            else
            {
                delete newRegistration;
                QMessageBox::warning(dialog, "Registration Error", "Could not add registration. Duplicate found.");
            }
        }
    }
}

void RegistrationList::setGUI()
{
    tableView->setModel(model);
    tableView->setColumnWidth(0, 190);
    tableView->setColumnWidth(1, 190);
    tableView->setColumnWidth(2, 120);
    tableView->setColumnWidth(3, 120);
    tableView->setColumnWidth(4, 260);
    tableView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    tableView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    tableView->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    tableView->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    tableView->setFixedHeight(440);
    QWidget *centralWidget(new QWidget(this));
    QVBoxLayout *mainLayout(new QVBoxLayout(centralWidget));
    QHBoxLayout *topLayout(new QHBoxLayout())
        , *bottomLayout(new QHBoxLayout())
        , *costLayout(new QHBoxLayout());
    QVBoxLayout *nameLayout(new QVBoxLayout())
        , *institutionLayout(new QVBoxLayout())
        , *dateLayout(new QVBoxLayout())
        , *typeLayout(new QVBoxLayout());
    QLabel *nameLabel(new QLabel("Name"));
    QLabel *institutionLabel(new QLabel("Institution"));
    QLabel *costLabel(new QLabel("Total Fee (R)"));
    QLabel *dateLabel(new QLabel("Date"));
    QLabel *typeLabel(new QLabel("Type"));
    nameLayout->addWidget(nameLabel);
    nameLayout->addWidget(nameInput);
    nameInput->setFixedSize(150, 26);
    institutionLayout->addWidget(institutionLabel);
    institutionLayout->addWidget(affiliationInput);
    affiliationInput->setFixedSize(150, 26);
    dateLayout->addWidget(dateLabel);
    dateLayout->addWidget(dateInput);
    dateInput->setFixedSize(100, 26);
    typeLayout->addWidget(typeLabel);
    typeLayout->addWidget(typeInput);
    typeInput->setFixedSize(100, 26);
    topLayout->addLayout(nameLayout);
    topLayout->addLayout(institutionLayout);
    topLayout->addLayout(dateLayout);
    topLayout->addLayout(typeLayout);
    topLayout->addStretch();
    topLayout->addWidget(filterButton);
    filterButton->setFixedSize(130, 26);
    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(tableView);
    mainLayout->addLayout(bottomLayout);
    bottomLayout->addLayout(costLayout);
    costLayout->addWidget(costLabel);
    costLayout->addWidget(totalCostDisplay);
    totalCostDisplay->setFixedSize(130, 26);
    totalCostDisplay->setMaximum(9999999999);
    bottomLayout->addStretch();
    bottomLayout->addWidget(addButton);
    bottomLayout->addWidget(loadButton);
    bottomLayout->addWidget(saveButton);
    dateInput->setFixedSize(130, 26);
    saveButton->setFixedSize(130, 26);
    loadButton->setFixedSize(130, 26);
    addButton->setFixedSize(130, 26);

    setCentralWidget(centralWidget);
    setFixedSize(900, 570);
}

void RegistrationList::addData(Registration* r)
{
    int row = model->rowCount();
    model->insertRow(row);

    QModelIndex index = model->index(row, 0);
    model->setData(index, r->getAttendee().getName());
    index = model->index(row, 1);
    model->setData(index, r->getAttendee().getAffiliation());
    index = model->index(row, 2);
    model->setData(index, r->calculateFee());
    index = model->index(row, 3);
    model->setData(index, r->getBookingDate());
    index = model->index(row, 4);
    model->setData(index, r->getAttendee().getEmail());
}

void RegistrationList::filterList()
{
    QList<Registration*> filteredList;

    QString name = nameInput->toPlainText().trimmed();
    QString affiliation = affiliationInput->toPlainText().trimmed();
    QString type = typeInput->currentText();
    QDate date = dateInput->date();

    double total = 0.0;

    for (Registration* c : m_AttendeeList)
    {
        bool matches = true;
        if (type != "All")
        {
            if (type == "Standard" && !(dynamic_cast<Registration*>(c) && !dynamic_cast<StudentRegistration*>(c) && !dynamic_cast<GuestRegistration*>(c)))
            {
                matches = false;
            }
            else if (type == "Student" && !dynamic_cast<StudentRegistration*>(c))
            {
                matches = false;
            }
            else if (type == "Guest" && !dynamic_cast<GuestRegistration*>(c))
            {
                matches = false;
            }
        }
        if (!name.isEmpty() && !c->getAttendee().getName().contains(name, Qt::CaseInsensitive))
        {
            matches = false;
        }
        if (!affiliation.isEmpty() && !c->getAttendee().getAffiliation().contains(affiliation, Qt::CaseInsensitive))
        {
            matches = false;
        }
        if (date.isValid() && c->getBookingDate() != date)
        {
            matches = false;
        }
        if (matches)
        {
            filteredList.append(c);
            total += c->calculateFee();
        }
    }

    model->removeRows(0, model->rowCount());

    for (Registration* c : filteredList)
    {
        addData(c);
    }

    totalCostDisplay->setValue(total);
}

void RegistrationList::saveToFile()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save Registration List"), "", tr("XML Files (*.xml)"));
    if (!fileName.isEmpty())
    {
        if (RegistrationListWriter::writeToFile(fileName, m_AttendeeList))
        {
            QMessageBox::information(this, tr("Success"), tr("Registration list saved successfully."));
        }
        else
        {
            QMessageBox::warning(this, tr("Error"), tr("Failed to save the registration list."));
        }
    }
}

void RegistrationList::loadFromFile()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open Registration List"), "", tr("XML Files (*.xml)"));
    if (!fileName.isEmpty())
    {
        RegistrationListReader reader;
        QList<Registration*> loadedRegistrations = reader.readFile(fileName);
        if (!loadedRegistrations.isEmpty())
        {
            for (Registration* reg : loadedRegistrations)
            {
                if (addRegistration(reg))
                {
                    addData(reg);
                }
                else
                {
                    delete reg;
                }
            }
            QMessageBox::information(this, tr("Success"), tr("Registration list loaded successfully."));
        }
        else
        {
            QMessageBox::critical(this, tr("Error"), tr("Failed to load registration list or the list is empty."));
        }
    }
}




RegistrationList::~RegistrationList()
{
    delete ui;
}

