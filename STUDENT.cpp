#include "STUDENT.h"

STUDENT::STUDENT()
{
    name = "";
    marks = nullptr; // Память под оценки пока не выделена
    count = 0;

    cout << "STUDENT: конструктор по умолчанию" << endl;
}

STUDENT::STUDENT(const string& name, const int* marks, int count)
{
    this->marks = nullptr; // Инициализируем указатель перед выделением памяти
    this->count = 0;

    setName(name); // Устанавливаем имя с проверкой
    setMarks(marks, count); // Создаем массив оценок

    cout << "STUDENT: конструктор с параметрами" << endl;
}

STUDENT::STUDENT(const STUDENT& other)
{
    name = other.name; // Копируем имя другого объекта
    count = other.count;
    marks = nullptr;

    if (count > 0)
    {
        marks = new int[count]; // Выделяем отдельную память для копии

        for (int i = 0; i < count; i++)
            marks[i] = other.marks[i]; // Копируем каждый элемент массива
    }

    cout << "STUDENT: конструктор копирования" << endl;
}

STUDENT::~STUDENT()
{
    delete[] marks; // Освобождаем память при уничтожении объекта

    cout << "STUDENT: деструктор" << endl;
}

void STUDENT::setName(const string& name)
{
    if (name.empty()) // Проверяем, не является ли строка пустой
        throw MyException("Фамилия и инициалы не могут быть пустыми");

    this->name = name; // Записываем значение в поле объекта
}

void STUDENT::setMarks(const int* marks, int count)
{
    if (count <= 0) // Проверяем количество оценок
        throw MyException("Количество оценок должно быть больше нуля");

    if (marks == nullptr) // Проверяем наличие исходного массива
        throw MyException("Массив оценок отсутствует");

    for (int i = 0; i < count; i++)
    {
        if (marks[i] < 2 || marks[i] > 5) // Проверяем допустимость оценок
            throw MyException("Оценка должна быть от 2 до 5");
    }

    int* newMarks = new int[count]; // Выделяем память под новый массив

    for (int i = 0; i < count; i++)
        newMarks[i] = marks[i]; // Переносим оценки в новый массив

    delete[] this->marks; // Освобождаем память старого массива

    this->marks = newMarks; // Сохраняем адрес нового массива
    this->count = count; // Обновляем количество оценок
}

void STUDENT::setMark(int index, int mark)
{
    if (index < 0 || index >= count) // Проверяем границы массива
        throw MyException("Неверный индекс оценки");

    if (mark < 2 || mark > 5)
        throw MyException("Оценка должна быть от 2 до 5");

    marks[index] = mark; // Заменяем оценку по указанному индексу
}

string STUDENT::getName() const
{
    return name;
}

int STUDENT::getCount() const
{
    return count;
}

int STUDENT::getMark(int index) const
{
    if (index < 0 || index >= count) // Не допускаем выхода за границы массива
        throw MyException("Неверный индекс оценки");

    return marks[index]; // Возвращаем нужную оценку
}

double STUDENT::getAverage() const
{
    if (count == 0) // Исключаем деление на ноль
        return 0;

    double sum = 0;

    for (int i = 0; i < count; i++)
        sum += marks[i]; // Суммируем все оценки студента

    return sum / count; // Находим среднее арифметическое
}

STUDENT& STUDENT::operator=(const STUDENT& other)
{
    if (this != &other) // Проверяем, не присваивается ли объект самому себе
    {
        name = other.name;

        int* newMarks = nullptr;

        if (other.count > 0)
        {
            newMarks = new int[other.count]; // Выделяем память под копию массива

            for (int i = 0; i < other.count; i++)
                newMarks[i] = other.marks[i]; // Копируем значения, а не адрес массива
        }

        delete[] marks; // Удаляем прежний массив оценок

        marks = newMarks; // Сохраняем адрес нового массива
        count = other.count;
    }

    return *this; // Возвращаем ссылку на текущий объект
}

istream& operator>>(istream& in, STUDENT& student)
{
    string name;
    int count;

    cout << "Введите фамилию и инициалы: ";
    getline(in >> ws, name); // Считываем строку целиком вместе с пробелами

    if (!in || name.empty()) // Проверяем успешность ввода
        throw MyException("Ошибка ввода фамилии и инициалов");

    cout << "Введите количество оценок: ";
    in >> count;

    if (!in || count <= 0)
        throw MyException("Неверное количество оценок");

    int* marks = new int[count]; // Создаем временный массив для ввода оценок

    try
    {
        for (int i = 0; i < count; i++)
        {
            cout << "Введите оценку " << i + 1 << ": ";
            in >> marks[i];

            if (!in || marks[i] < 2 || marks[i] > 5) // Проверяем введенное значение
                throw MyException("Оценка должна быть от 2 до 5");
        }

        student.setName(name); // Передаем введенное имя объекту
        student.setMarks(marks, count); // Копируем оценки в массив объекта
    }
    catch (...) // Перехватываем любое возникшее исключение
    {
        delete[] marks; // Освобождаем временный массив при ошибке
        throw; // Передаем исключение дальше для обработки
    }

    delete[] marks; // Удаляем временный массив после успешного ввода

    return in; // Возвращаем поток для последовательного ввода
}

ostream& operator<<(ostream& out, const STUDENT& student)
{
    out << "Фамилия и инициалы: " << student.name << endl;
    out << "Оценки: ";

    for (int i = 0; i < student.count; i++)
        out << student.marks[i] << " "; // Выводим все оценки через пробел

    out << endl;
    out << "Средний балл: " << student.getAverage() << endl;

    return out; // Возвращаем поток для последовательного вывода
}