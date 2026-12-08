#include "GROUP.h"

GROUP::GROUP()
{
    number = 0;
    subjects = nullptr; // Массив предметов пока отсутствует
    subjectCount = 0;
    students = nullptr; // Массив студентов пока отсутствует
    studentCount = 0;

    cout << "GROUP: конструктор по умолчанию" << endl;
}

GROUP::GROUP(int number, const string* subjects, int subjectCount)
{
    this->number = 0;
    this->subjects = nullptr;
    this->subjectCount = 0;
    students = nullptr;
    studentCount = 0;

    setNumber(number); // Устанавливаем номер группы с проверкой
    setSubjects(subjects, subjectCount);

    cout << "GROUP: конструктор с параметрами" << endl;
}

GROUP::GROUP(const GROUP& other)
{
    number = 0;
    subjects = nullptr;
    subjectCount = 0;
    students = nullptr;
    studentCount = 0;

    *this = other; // Используем перегруженный оператор присваивания

    cout << "GROUP: конструктор копирования" << endl;
}

GROUP::~GROUP()
{
    delete[] subjects; // Освобождаем массив предметов
    delete[] students; // Уничтожаем массив студентов и вызываем их деструкторы

    cout << "GROUP: деструктор" << endl;
}

void GROUP::setNumber(int number)
{
    if (number <= 0)
        throw MyException("Номер группы должен быть положительным");

    this->number = number;
}

void GROUP::setSubjects(const string* subjects, int count)
{
    if (count <= 0)
        throw MyException("Количество предметов должно быть больше нуля");

    if (subjects == nullptr)
        throw MyException("Массив предметов отсутствует");

    if (studentCount > 0 && count != subjectCount)
        throw MyException("Нельзя изменить количество предметов при наличии студентов");

    for (int i = 0; i < count; i++)
    {
        if (subjects[i].empty())
            throw MyException("Название предмета не может быть пустым");
    }

    string* newSubjects = new string[count]; // Выделяем память под новый массив

    try
    {
        for (int i = 0; i < count; i++)
            newSubjects[i] = subjects[i];
    }
    catch (...)
    {
        delete[] newSubjects;
        throw;
    }

    delete[] this->subjects; // Удаляем предыдущий массив предметов

    this->subjects = newSubjects;
    subjectCount = count;
}

void GROUP::setSubject(int index, const string& subject)
{
    if (index < 0 || index >= subjectCount)
        throw MyException("Неверный индекс предмета");

    if (subject.empty())
        throw MyException("Название предмета не может быть пустым");

    subjects[index] = subject; // Изменяем название выбранного предмета
}

void GROUP::setStudent(int index, const STUDENT& student)
{
    if (index < 0 || index >= studentCount)
        throw MyException("Неверный индекс студента");

    if (student.getCount() != subjectCount)
        throw MyException("Количество оценок не соответствует количеству предметов");

    students[index] = student; // Заменяем данные выбранного студента
}

int GROUP::getNumber() const
{
    return number;
}

int GROUP::getSubjectCount() const
{
    return subjectCount;
}

int GROUP::getStudentCount() const
{
    return studentCount;
}

string GROUP::getSubject(int index) const
{
    if (index < 0 || index >= subjectCount)
        throw MyException("Неверный индекс предмета");

    return subjects[index];
}

const STUDENT& GROUP::getStudent(int index) const
{
    if (index < 0 || index >= studentCount)
        throw MyException("Неверный индекс студента");

    return students[index]; // Возвращаем ссылку без копирования объекта
}

double GROUP::getAverage() const
{
    if (studentCount == 0)
        return 0; // Исключаем деление на ноль

    double sum = 0;

    for (int i = 0; i < studentCount; i++)
        sum += students[i].getAverage(); // Суммируем средние баллы студентов

    return sum / studentCount;
}

void GROUP::addStudent(const STUDENT& student, int position)
{
    if (position < 0 || position > studentCount)
        throw MyException("Неверная позиция добавления");

    if (subjectCount == 0)
        throw MyException("В группе отсутствуют предметы");

    if (student.getCount() != subjectCount)
        throw MyException("Количество оценок не соответствует количеству предметов");

    STUDENT* newStudents = new STUDENT[studentCount + 1]; // Увеличиваем размер массива на один

    try
    {
        for (int i = 0; i < position; i++)
            newStudents[i] = students[i]; // Копируем студентов до позиции вставки

        newStudents[position] = student; // Вставляем нового студента

        for (int i = position; i < studentCount; i++)
            newStudents[i + 1] = students[i]; // Сдвигаем оставшихся студентов вправо
    }
    catch (...)
    {
        delete[] newStudents;
        throw;
    }

    delete[] students; // Освобождаем память старого массива

    students = newStudents;
    studentCount++;
}

void GROUP::deleteStudent(int position)
{
    if (position < 0 || position >= studentCount)
        throw MyException("Неверная позиция удаления");

    STUDENT* newStudents = nullptr;

    if (studentCount > 1)
    {
        newStudents = new STUDENT[studentCount - 1]; // Создаем массив меньшего размера

        try
        {
            for (int i = 0; i < position; i++)
                newStudents[i] = students[i];

            for (int i = position + 1; i < studentCount; i++)
                newStudents[i - 1] = students[i]; // Сдвигаем элементы влево
        }
        catch (...)
        {
            delete[] newStudents;
            throw;
        }
    }

    delete[] students;

    students = newStudents;
    studentCount--; // Уменьшаем количество студентов
}

void GROUP::editStudent(int position)
{
    if (position < 0 || position >= studentCount)
        throw MyException("Неверная позиция редактирования");

    STUDENT student; // Создаем временный объект для новых данных

    cin >> student;

    setStudent(position, student); // Заменяем запись после проверки количества оценок
}

void GROUP::showExcellentStudents() const
{
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].getAverage() > 4.0)
        {
            cout << students[i].getName()
                 << ", группа " << number << endl;
        }
    }
}

GROUP& GROUP::operator=(const GROUP& other)
{
    if (this != &other) // Проверяем самоприсваивание
    {
        string* newSubjects = nullptr;
        STUDENT* newStudents = nullptr;

        try
        {
            if (other.subjectCount > 0)
            {
                newSubjects = new string[other.subjectCount];

                for (int i = 0; i < other.subjectCount; i++)
                    newSubjects[i] = other.subjects[i]; // Копируем названия предметов
            }

            if (other.studentCount > 0)
            {
                newStudents = new STUDENT[other.studentCount];

                for (int i = 0; i < other.studentCount; i++)
                    newStudents[i] = other.students[i]; // Копируем объекты студентов
            }
        }
        catch (...)
        {
            delete[] newSubjects;
            delete[] newStudents;
            throw;
        }

        delete[] subjects; // Освобождаем прежние массивы
        delete[] students;

        number = other.number;
        subjectCount = other.subjectCount;
        studentCount = other.studentCount;

        subjects = newSubjects; // Сохраняем адреса новых массивов
        students = newStudents;
    }

    return *this;
}

ostream& operator<<(ostream& out, const GROUP& group)
{
    out << "\nНомер группы: " << group.number << endl;
    out << "Количество предметов: " << group.subjectCount << endl;

    out << "Предметы:" << endl;

    for (int i = 0; i < group.subjectCount; i++)
        out << i + 1 << ". " << group.subjects[i] << endl;

    out << "Количество студентов: " << group.studentCount << endl;

    for (int i = 0; i < group.studentCount; i++)
    {
        out << "\nСтудент " << i + 1 << ":" << endl;
        out << group.students[i]; // Используем перегруженный оператор вывода STUDENT
    }

    out << "\nСредний балл группы: " << group.getAverage() << endl;

    return out;
}