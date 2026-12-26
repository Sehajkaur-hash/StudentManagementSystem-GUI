#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QVector>

struct Student
{
    QString name;
    int rollNo;
    float marks;
};

class MainWindow : public QMainWindow
{
public:
    MainWindow(QWidget *parent = nullptr);

private:
    QLineEdit *nameInput;
    QLineEdit *rollInput;
    QLineEdit *marksInput;
    QLineEdit *searchInput;

    QTableWidget *table;

    QVector<Student> students;

    void addStudent();
    void displayStudents();
    void searchStudent();
    void updateStudent();
    void deleteStudent();
    void sortStudents();
    void saveData();
    void loadData();
    void clearInputs();
};

#endif