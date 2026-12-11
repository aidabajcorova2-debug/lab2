#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include "GROUP.h"
#include "TextProcessor.h"
#include "MyException.h"

using namespace std;

int readInt(const string& message)
{
    string line;
    int value;
    char extra;

    cout << message << flush; // Принудительно выводим приглашение

    if (!getline(cin, line))
        throw MyException("Ввод завершен");

    istringstream input(line); // Создаем строковый поток для проверки числа

    if (!(input >> value))
        throw MyException("Необходимо ввести целое число");

    if (input >> extra)
        throw MyException("Введены лишние символы");

    return value;
}

string readString(const string& message)
{
    string value;

    cout << message << flush;

    if (!getline(cin, value))
        throw MyException("Ошибка ввода строки");

    if (value.empty())
        throw MyException("Строка не может быть пустой");

    return value;
}

void sortGroups(GROUP* groups, int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (groups[j].getNumber() > groups[j + 1].getNumber())
            {
                GROUP temp(groups[j]); // Копируем первую группу

                groups[j] = groups[j + 1];
                groups[j + 1] = temp; // Меняем группы местами
            }
        }
    }
}

bool groupExists(const GROUP* groups, int count, int number, int except = -1)
{
    for (int i = 0; i < count; i++)
    {
        if (i != except && groups[i].getNumber() == number)
            return true;
    }

    return false;
}

void showGroups(const GROUP* groups, int count)
{
    if (count == 0)
    {
        cout << "Группы отсутствуют" << endl;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << i + 1 << ". Группа "
             << groups[i].getNumber()
             << ", студентов: "
             << groups[i].getStudentCount() << endl;
    }
}

int selectGroup(const GROUP* groups, int count)
{
    if (count == 0)
        throw MyException("Список групп пуст");

    showGroups(groups, count);

    int position = readInt("Выберите группу: ");

    if (position < 1 || position > count)
        throw MyException("Неверная позиция группы");

    return position - 1; // Переходим к индексации с нуля
}

void readSubjects(GROUP& group)
{
    int count = readInt("Введите количество предметов: ");

    if (count <= 0)
        throw MyException("Количество предметов должно быть больше нуля");

    string* subjects = new string[count]; // Создаем динамический массив предметов

    try
    {
        for (int i = 0; i < count; i++)
        {
            subjects[i] = readString(
                "Введите название предмета " +
                to_string(i + 1) + ": "
            );
        }

        group.setSubjects(subjects, count);
    }
    catch (...)
    {
        delete[] subjects; // Освобождаем память при возникновении исключения
        throw;
    }

    delete[] subjects;
}

void addGroup(GROUP*& groups, int& count)
{
    int number = readInt("Введите номер новой группы: ");

    if (groupExists(groups, count, number))
        throw MyException("Группа с таким номером уже существует");

    GROUP group; // Создаем временную группу

    group.setNumber(number);

    readSubjects(group);

    cout << "Допустимые позиции: от 1 до "
         << count + 1 << endl;

    int position = readInt("Введите позицию добавления: ");

    if (position < 1 || position > count + 1)
        throw MyException("Неверная позиция добавления");

    position--;

    GROUP* newGroups = new GROUP[count + 1]; // Увеличиваем размер массива

    try
    {
        for (int i = 0; i < position; i++)
            newGroups[i] = groups[i];

        newGroups[position] = group; // Добавляем новую группу

        for (int i = position; i < count; i++)
            newGroups[i + 1] = groups[i];
    }
    catch (...)
    {
        delete[] newGroups;
        throw;
    }

    delete[] groups; // Удаляем старый массив

    groups = newGroups;
    count++;

    sortGroups(groups, count); // Сортируем группы по номеру

    cout << "Группа добавлена" << endl;
}

void deleteGroup(GROUP*& groups, int& count)
{
    int position = selectGroup(groups, count);

    GROUP* newGroups = nullptr;

    if (count > 1)
    {
        newGroups = new GROUP[count - 1];

        try
        {
            for (int i = 0; i < position; i++)
                newGroups[i] = groups[i];

            for (int i = position + 1; i < count; i++)
                newGroups[i - 1] = groups[i]; // Пропускаем удаляемую группу
        }
        catch (...)
        {
            delete[] newGroups;
            throw;
        }
    }

    delete[] groups;

    groups = newGroups;
    count--;

    cout << "Группа удалена" << endl;
}

void readStudent(const GROUP& group, STUDENT& student)
{
    cout << "Предметы группы:" << endl;

    for (int i = 0; i < group.getSubjectCount(); i++)
    {
        cout << i + 1 << ". "
             << group.getSubject(i) << endl;
    }

    cout << "Необходимое количество оценок: "
         << group.getSubjectCount() << endl;

    try
    {
        cin >> student; // Используем перегруженный оператор ввода STUDENT

        if (!cin)
            throw MyException("Ошибка ввода данных студента");
    }
    catch (...)
    {
        if (!cin.eof())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        throw;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Удаляем остаток строки после оператора >>

    if (student.getCount() != group.getSubjectCount())
        throw MyException("Количество оценок не соответствует количеству предметов");
}

void changeSubjects(GROUP& group)
{
    GROUP newGroup; // Создаем временную группу

    newGroup.setNumber(group.getNumber());

    readSubjects(newGroup);

    for (int i = 0; i < group.getStudentCount(); i++)
    {
        STUDENT student;

        student.setName(group.getStudent(i).getName());

        cout << "\nСтудент: "
             << student.getName() << endl;

        int count = newGroup.getSubjectCount();

        int* marks = new int[count]; // Создаем массив новых оценок

        try
        {
            for (int j = 0; j < count; j++)
            {
                marks[j] = readInt(
                    "Оценка по предмету " +
                    newGroup.getSubject(j) + ": "
                );

                if (marks[j] < 2 || marks[j] > 5)
                    throw MyException("Оценка должна быть от 2 до 5");
            }

            student.setMarks(marks, count);

            newGroup.addStudent(
                student,
                newGroup.getStudentCount()
            );
        }
        catch (...)
        {
            delete[] marks;
            throw;
        }

        delete[] marks;
    }

    group = newGroup; // Сохраняем изменения после успешного ввода
}

void editGroup(GROUP* groups, int count)
{
    int position = selectGroup(groups, count);

    cout << "\n1. Изменить номер группы" << endl;
    cout << "2. Изменить название предмета" << endl;
    cout << "3. Изменить список предметов" << endl;
    cout << "0. Назад" << endl;

    int choice = readInt("Выберите действие: ");

    switch (choice)
    {
        case 1:
        {
            int number = readInt("Введите новый номер группы: ");

            if (groupExists(groups, count, number, position))
                throw MyException("Группа с таким номером уже существует");

            groups[position].setNumber(number);

            sortGroups(groups, count);

            break;
        }

        case 2:
        {
            for (int i = 0; i < groups[position].getSubjectCount(); i++)
            {
                cout << i + 1 << ". "
                     << groups[position].getSubject(i) << endl;
            }

            int index = readInt("Выберите предмет: ");

            if (index < 1 || index > groups[position].getSubjectCount())
                throw MyException("Неверный номер предмета");

            string subject = readString("Введите новое название: ");

            groups[position].setSubject(index - 1, subject);

            break;
        }

        case 3:
            changeSubjects(groups[position]);
            break;

        case 0:
            return;

        default:
            throw MyException("Неверный пункт меню");
    }

    cout << "Данные группы изменены" << endl;
}

int selectStudent(const GROUP& group)
{
    if (group.getStudentCount() == 0)
        throw MyException("В группе нет студентов");

    for (int i = 0; i < group.getStudentCount(); i++)
    {
        cout << i + 1 << ". "
             << group.getStudent(i).getName() << endl;
    }

    int position = readInt("Выберите студента: ");

    if (position < 1 || position > group.getStudentCount())
        throw MyException("Неверная позиция студента");

    return position - 1;
}

void addStudent(GROUP* groups, int count)
{
    int index = selectGroup(groups, count);

    STUDENT student;

    readStudent(groups[index], student);

    cout << "Допустимые позиции: от 1 до "
         << groups[index].getStudentCount() + 1 << endl;

    int position = readInt("Введите позицию добавления: ");

    if (position < 1 || position > groups[index].getStudentCount() + 1)
        throw MyException("Неверная позиция добавления");

    groups[index].addStudent(student, position - 1);

    cout << "Студент добавлен" << endl;
}

void deleteStudent(GROUP* groups, int count)
{
    int index = selectGroup(groups, count);

    int position = selectStudent(groups[index]);

    groups[index].deleteStudent(position);

    cout << "Студент удален" << endl;
}

void editStudent(GROUP* groups, int count)
{
    int index = selectGroup(groups, count);

    int position = selectStudent(groups[index]);

    STUDENT student(groups[index].getStudent(position)); // Копируем данные студента

    cout << "\n1. Изменить фамилию и инициалы" << endl;
    cout << "2. Изменить отдельную оценку" << endl;
    cout << "3. Изменить все данные студента" << endl;
    cout << "0. Назад" << endl;

    int choice = readInt("Выберите действие: ");

    switch (choice)
    {
        case 1:
        {
            string name = readString("Введите фамилию и инициалы: ");

            student.setName(name);

            break;
        }

        case 2:
        {
            for (int i = 0; i < groups[index].getSubjectCount(); i++)
            {
                cout << i + 1 << ". "
                     << groups[index].getSubject(i)
                     << ": " << student.getMark(i) << endl;
            }

            int markIndex = readInt("Выберите предмет: ");

            if (markIndex < 1 || markIndex > student.getCount())
                throw MyException("Неверный номер предмета");

            int mark = readInt("Введите новую оценку: ");

            student.setMark(markIndex - 1, mark);

            break;
        }

        case 3:
            readStudent(groups[index], student);
            break;

        case 0:
            return;

        default:
            throw MyException("Неверный пункт меню");
    }

    groups[index].setStudent(position, student); // Сохраняем измененные данные

    cout << "Данные студента изменены" << endl;
}

void showAll(const GROUP* groups, int count)
{
    if (count == 0)
    {
        cout << "Группы отсутствуют" << endl;
        return;
    }

    for (int i = 0; i < count; i++)
        cout << groups[i]; // Используем перегруженный оператор вывода GROUP
}

void showExcellentStudents(const GROUP* groups, int count)
{
    bool found = false;

    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < groups[i].getStudentCount(); j++)
        {
            if (groups[i].getStudent(j).getAverage() > 4.0)
                found = true;
        }

        groups[i].showExcellentStudents();
    }

    if (!found)
        cout << "Студенты со средним баллом больше 4.0 отсутствуют" << endl;
}

void showMenu()
{
    cout << "\nМеню:" << endl;
    cout << "1. Добавить группу" << endl;
    cout << "2. Удалить группу" << endl;
    cout << "3. Редактировать группу" << endl;
    cout << "4. Добавить студента" << endl;
    cout << "5. Удалить студента" << endl;
    cout << "6. Редактировать студента" << endl;
    cout << "7. Вывести все группы" << endl;
    cout << "8. Вывести студентов со средним баллом больше 4.0" << endl;
    cout << "9. Вывести информацию об отдельной группе" << endl;
    cout << "10. Обработать текстовый файл" << endl;
    cout << "0. Выход" << endl;
}

int main()
{
    GROUP* groups = nullptr; // Динамический массив групп

    int count = 0;
    int choice = -1;

    while (choice != 0)
    {
        showMenu();

        try
        {
            choice = readInt("Выберите действие: ");

            switch (choice)
            {
                case 1:
                    addGroup(groups, count);
                    break;

                case 2:
                    deleteGroup(groups, count);
                    break;

                case 3:
                    editGroup(groups, count);
                    break;

                case 4:
                    addStudent(groups, count);
                    break;

                case 5:
                    deleteStudent(groups, count);
                    break;

                case 6:
                    editStudent(groups, count);
                    break;

                case 7:
                    showAll(groups, count);
                    break;

                case 8:
                    showExcellentStudents(groups, count);
                    break;

                case 9:
                {
                    int position = selectGroup(groups, count);

                    cout << groups[position];

                    break;
                }

                case 10:
                    processFile(); // Обрабатываем текстовый файл
                    break;

                case 0:
                    cout << "Завершение программы" << endl;
                    break;

                default:
                    throw MyException("Неверный пункт меню");
            }
        }
        catch (const MyException& error)
        {
            if (cin.eof())
                break;

            cout << "Ошибка: " << error.getMessage() << endl;

            if (cin.fail()) // Очищаем поток только при наличии ошибки ввода
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    delete[] groups; // Освобождаем динамическую память

    return 0;
}