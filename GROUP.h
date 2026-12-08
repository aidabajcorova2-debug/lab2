#ifndef GROUP_H
#define GROUP_H

#include "STUDENT.h"
#include <string>

using namespace std;

class GROUP
{
private:
    int number; // Номер группы
    string* subjects; // Динамический массив названий предметов
    int subjectCount; // Количество предметов
    STUDENT* students; // Динамический массив студентов
    int studentCount; // Количество студентов

public:
    GROUP(); // Конструктор по умолчанию
    GROUP(int number, const string* subjects, int subjectCount); // Конструктор с параметрами
    GROUP(const GROUP& other); // Конструктор копирования
    ~GROUP(); // Деструктор

    void setNumber(int number);
    void setSubjects(const string* subjects, int count);
    void setSubject(int index, const string& subject);
    void setStudent(int index, const STUDENT& student);

    int getNumber() const;
    int getSubjectCount() const;
    int getStudentCount() const;
    string getSubject(int index) const;
    const STUDENT& getStudent(int index) const;
    double getAverage() const; // Вычисление среднего балла группы

    void addStudent(const STUDENT& student, int position); // Добавление на указанную позицию
    void deleteStudent(int position); // Удаление студента
    void editStudent(int position); // Редактирование данных студента
    void showExcellentStudents() const; // Вывод студентов со средним баллом больше 4.0

    GROUP& operator=(const GROUP& other); // Глубокое копирование при присваивании

    friend ostream& operator<<(ostream& out, const GROUP& group); // Вывод информации о группе
};

#endif