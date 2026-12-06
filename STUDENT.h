#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
#include "MyException.h"

using namespace std;

class STUDENT
{
private:
    string name; // Фамилия и инициалы студента
    int* marks; // Указатель на динамический массив оценок
    int count; // Количество оценок

public:
    STUDENT(); // Конструктор по умолчанию
    STUDENT(const string& name, const int* marks, int count); // Конструктор с параметрами
    STUDENT(const STUDENT& other); // Конструктор копирования
    ~STUDENT(); // Деструктор

    void setName(const string& name); // Изменение имени
    void setMarks(const int* marks, int count); // Замена массива оценок
    void setMark(int index, int mark); // Изменение отдельной оценки

    string getName() const; // Получение имени
    int getCount() const; // Получение количества оценок
    int getMark(int index) const; // Получение оценки по индексу
    double getAverage() const; // Вычисление среднего балла

    STUDENT& operator=(const STUDENT& other); // Перегрузка присваивания

    friend istream& operator>>(istream& in, STUDENT& student); // Перегрузка ввода
    friend ostream& operator<<(ostream& out, const STUDENT& student); // Перегрузка вывода
};

#endif