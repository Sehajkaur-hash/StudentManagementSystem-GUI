
#include "mainwindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QHeaderView>
#include <QCoreApplication>
#include <QAbstractItemView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Student Management System");
    resize(1150, 750);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    central->setStyleSheet(
        "QWidget { background: #F3F6FC; color: #26334A; font-family: Segoe UI; font-size: 13px; }"
        "QLineEdit { background: white; border: 1px solid #DCE3EF; border-radius: 8px; padding: 11px; }"
        "QPushButton { background: #3157D5; color: white; border: none; border-radius: 8px; padding: 11px 16px; font-weight: bold; }"
        "QPushButton:hover { background: #2444B5; }"
        "QTableWidget { background: white; border: none; border-radius: 10px; gridline-color: #EEF1F7; selection-background-color: #DCE7FF; selection-color: #26334A; }"
        "QHeaderView::section { background: #EAF0FC; padding: 12px; border: none; font-weight: bold; }"
        );

    QHBoxLayout *root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // SIDEBAR
    QWidget *sidebar = new QWidget;
    sidebar->setFixedWidth(220);
    sidebar->setStyleSheet("background: #17233F; color: white;");

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(18, 30, 18, 20);

    QLabel *logo = new QLabel("STUDENT\nMANAGEMENT");
    logo->setStyleSheet("font-size: 21px; font-weight: bold; color: white;");
    sideLayout->addWidget(logo);
    sideLayout->addSpacing(35);

    QLabel *menuTitle = new QLabel("MAIN MENU");
    menuTitle->setStyleSheet("color: #91A2C5;");
    sideLayout->addWidget(menuTitle);

    QPushButton *dashboardBtn = new QPushButton("Dashboard");
    QPushButton *studentsBtn = new QPushButton("Students");
    QPushButton *addBtn = new QPushButton("Add Student");

    for(auto b : {dashboardBtn, studentsBtn, addBtn})
    {
        b->setStyleSheet(
            "QPushButton { background: transparent; color: white; text-align: left; padding: 13px; }"
            "QPushButton:hover { background: #30466F; }"
            );
        sideLayout->addWidget(b);
    }

    sideLayout->addStretch();

    QLabel *footer = new QLabel("Student Management\nVersion 2.0");
    footer->setStyleSheet("color: #91A2C5;");
    sideLayout->addWidget(footer);

    root->addWidget(sidebar);

    // MAIN CONTENT
    QWidget *content = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(content);
    layout->setContentsMargins(30, 25, 30, 25);
    layout->setSpacing(15);

    QLabel *heading = new QLabel("Dashboard");
    heading->setStyleSheet(
        "font-size: 28px; font-weight: bold; color: #17233F;"
        );
    layout->addWidget(heading);

    QLabel *subtitle = new QLabel(
        "Welcome back! Manage your student records."
        );
    subtitle->setStyleSheet("color: #7A879D;");
    layout->addWidget(subtitle);

    // STATISTICS
    QHBoxLayout *cards = new QHBoxLayout;

    auto createCard = [](QString title, QString value, QString color)
    {
        QWidget *card = new QWidget;
        card->setMinimumHeight(95);
        card->setStyleSheet("background: white; border-radius: 12px;");

        QVBoxLayout *v = new QVBoxLayout(card);

        QLabel *t = new QLabel(title);
        t->setStyleSheet("color: #7A879D; font-size: 12px;");

        QLabel *val = new QLabel(value);
        val->setStyleSheet(
            "font-size: 25px; font-weight: bold; color: " + color + ";"
            );

        v->addWidget(t);
        v->addWidget(val);

        return card;
    };

    float average = 0;
    float highest = 0;

    for(const Student &s : students)
    {
        average += s.marks;
        if(s.marks > highest)
            highest = s.marks;
    }

    if(!students.isEmpty())
        average /= students.size();

    cards->addWidget(createCard(
        "TOTAL STUDENTS", QString::number(students.size()), "#3157D5"
        ));

    cards->addWidget(createCard(
        "AVERAGE MARKS", QString::number(average, 'f', 1), "#159B80"
        ));

    cards->addWidget(createCard(
        "HIGHEST MARKS", QString::number(highest, 'f', 1), "#E49A35"
        ));

    layout->addLayout(cards);

    QLabel *formTitle = new QLabel("Student Details");
    formTitle->setStyleSheet("font-size: 19px; font-weight: bold;");
    layout->addWidget(formTitle);

    nameInput = new QLineEdit;
    nameInput->setPlaceholderText("Enter student name");

    rollInput = new QLineEdit;
    rollInput->setPlaceholderText("Enter roll number");

    marksInput = new QLineEdit;
    marksInput->setPlaceholderText("Enter marks (0-100)");

    QHBoxLayout *inputs = new QHBoxLayout;
    inputs->addWidget(nameInput);
    inputs->addWidget(rollInput);
    inputs->addWidget(marksInput);
    layout->addLayout(inputs);

    QPushButton *addButton = new QPushButton("Add Student");
    QPushButton *updateButton = new QPushButton("Update");
    QPushButton *deleteButton = new QPushButton("Delete");
    QPushButton *clearButton = new QPushButton("Clear");
    QPushButton *sortButton = new QPushButton("Sort Marks");

    QHBoxLayout *actions = new QHBoxLayout;
    actions->addWidget(addButton);
    actions->addWidget(updateButton);
    actions->addWidget(deleteButton);
    actions->addWidget(clearButton);
    actions->addWidget(sortButton);

    layout->addLayout(actions);

    QLabel *recordsTitle = new QLabel("Student Records");
    recordsTitle->setStyleSheet("font-size: 19px; font-weight: bold;");
    layout->addWidget(recordsTitle);

    searchInput = new QLineEdit;
    searchInput->setPlaceholderText("Search by roll number...");

    QPushButton *searchButton = new QPushButton("Search");

    QHBoxLayout *searchLayout = new QHBoxLayout;
    searchLayout->addWidget(searchInput);
    searchLayout->addWidget(searchButton);
    layout->addLayout(searchLayout);

    table = new QTableWidget;
    table->setColumnCount(3);
    table->setHorizontalHeaderLabels(
        {"Student Name", "Roll Number", "Marks"}
        );

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout->addWidget(table);
    root->addWidget(content);

    connect(addButton, &QPushButton::clicked,
            this, [this]() { addStudent(); });

    connect(updateButton, &QPushButton::clicked,
            this, [this]() { updateStudent(); });

    connect(deleteButton, &QPushButton::clicked,
            this, [this]() { deleteStudent(); });

    connect(clearButton, &QPushButton::clicked,
            this, [this]() { clearInputs(); });

    connect(sortButton, &QPushButton::clicked,
            this, [this]() { sortStudents(); });

    connect(searchButton, &QPushButton::clicked,
            this, [this]() { searchStudent(); });

    connect(dashboardBtn, &QPushButton::clicked,
            this, [this]() {
                displayStudents();
                clearInputs();
            });

    connect(studentsBtn, &QPushButton::clicked,
            this, [this]() {
                displayStudents();
            });

    connect(addBtn, &QPushButton::clicked,
            this, [this]() {
                nameInput->setFocus();
            });

    connect(table, &QTableWidget::itemSelectionChanged,
            this, [this]()
            {
                int row = table->currentRow();

                if(row >= 0 && row < students.size())
                {
                    nameInput->setText(students[row].name);
                    rollInput->setText(QString::number(students[row].rollNo));
                    marksInput->setText(QString::number(students[row].marks));
                }
            });

    loadData();
    displayStudents();
}

// ADD STUDENT
void MainWindow::addStudent()
{
    QString name = nameInput->text().trimmed();
    bool rollOk, marksOk;

    int roll = rollInput->text().toInt(&rollOk);
    float marks = marksInput->text().toFloat(&marksOk);

    if(name.isEmpty() || !rollOk || !marksOk ||
        roll <= 0 || marks < 0 || marks > 100)
    {
        QMessageBox::warning(this, "Invalid Input", "Enter valid student details.");
        return;
    }

    for(const Student &s : students)
    {
        if(s.rollNo == roll)
        {
            QMessageBox::warning(this, "Duplicate", "Roll number already exists.");
            return;
        }
    }

    Student s;
    s.name = name;
    s.rollNo = roll;
    s.marks = marks;

    students.append(s);

    saveData();
    displayStudents();
    clearInputs();

    QMessageBox::information(this, "Success", "Student added successfully!");
}

// DISPLAY STUDENTS
void MainWindow::displayStudents()
{
    table->setRowCount(students.size());

    for(int i = 0; i < students.size(); i++)
    {
        table->setItem(i, 0, new QTableWidgetItem(students[i].name));
        table->setItem(i, 1, new QTableWidgetItem(QString::number(students[i].rollNo)));
        table->setItem(i, 2, new QTableWidgetItem(QString::number(students[i].marks)));
    }
}

// SEARCH STUDENT
void MainWindow::searchStudent()
{
    bool ok;
    int roll = searchInput->text().toInt(&ok);

    if(!ok)
    {
        QMessageBox::warning(this, "Search", "Enter a valid roll number.");
        return;
    }

    for(int i = 0; i < students.size(); i++)
    {
        if(students[i].rollNo == roll)
        {
            table->selectRow(i);

            QMessageBox::information(
                this, "Student Found",
                "Name: " + students[i].name +
                    "\nRoll: " + QString::number(roll) +
                    "\nMarks: " + QString::number(students[i].marks)
                );
            return;
        }
    }

    QMessageBox::information(this, "Not Found", "Student not found.");
}

// UPDATE STUDENT
void MainWindow::updateStudent()
{
    int row = table->currentRow();

    if(row < 0 || row >= students.size())
    {
        QMessageBox::warning(this, "Update", "Select a student first.");
        return;
    }

    QString name = nameInput->text().trimmed();
    bool rollOk, marksOk;

    int roll = rollInput->text().toInt(&rollOk);
    float marks = marksInput->text().toFloat(&marksOk);

    if(name.isEmpty() || !rollOk || !marksOk ||
        roll <= 0 || marks < 0 || marks > 100)
    {
        QMessageBox::warning(this, "Invalid", "Enter valid details.");
        return;
    }

    for(int i = 0; i < students.size(); i++)
    {
        if(i != row && students[i].rollNo == roll)
        {
            QMessageBox::warning(this, "Duplicate", "Roll number already exists.");
            return;
        }
    }

    students[row].name = name;
    students[row].rollNo = roll;
    students[row].marks = marks;

    saveData();
    displayStudents();
    clearInputs();

    QMessageBox::information(this, "Updated", "Student updated successfully!");
}

// DELETE STUDENT
void MainWindow::deleteStudent()
{
    int row = table->currentRow();

    if(row < 0 || row >= students.size())
    {
        QMessageBox::warning(this, "Delete", "Select a student first.");
        return;
    }

    if(QMessageBox::question(
            this, "Confirm Delete", "Delete selected student?"
            ) == QMessageBox::Yes)
    {
        students.removeAt(row);
        saveData();
        displayStudents();
        clearInputs();
    }
}

// SORT STUDENTS
void MainWindow::sortStudents()
{
    for(int i = 0; i < students.size() - 1; i++)
    {
        for(int j = 0; j < students.size() - i - 1; j++)
        {
            if(students[j].marks < students[j + 1].marks)
            {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    saveData();
    displayStudents();
}

// CLEAR INPUTS
void MainWindow::clearInputs()
{
    nameInput->clear();
    rollInput->clear();
    marksInput->clear();
    searchInput->clear();
    table->clearSelection();
}

// SAVE DATA
void MainWindow::saveData()
{
    QString path = QCoreApplication::applicationDirPath() + "/students.txt";

    QFile file(path);

    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "File Error", "Unable to save data.");
        return;
    }

    QTextStream out(&file);

    for(const Student &s : students)
    {
        out << s.name << "\t" << s.rollNo << "\t" << s.marks << "\n";
    }

    file.close();
}

// LOAD DATA
void MainWindow::loadData()
{
    QString path = QCoreApplication::applicationDirPath() + "/students.txt";

    QFile file(path);

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);

    while(!in.atEnd())
    {
        QString line = in.readLine();
        QStringList parts = line.split('\t');

        if(parts.size() != 3)
            continue;

        bool rollOk, marksOk;

        Student s;
        s.name = parts[0];
        s.rollNo = parts[1].toInt(&rollOk);
        s.marks = parts[2].toFloat(&marksOk);

        if(rollOk && marksOk && !s.name.isEmpty() &&
            s.rollNo > 0 && s.marks >= 0 && s.marks <= 100)
        {
            students.append(s);
        }
    }

    file.close();
}
