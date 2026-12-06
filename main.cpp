#include <iostream>
#include "STUDENT.h"
#include "MyException.h"

using namespace std;

int main()
{
    try
    {
        STUDENT student; // Создаем объект студента

        cin >> student; // Вызываем перегруженный оператор ввода

        cout << "\nДанные студента:" << endl;
        cout << student; // Вызываем перегруженный оператор вывода

        if (student.getAverage() > 4.0)
            cout << "Средний балл больше 4.0" << endl;
        else
            cout << "Средний балл не превышает 4.0" << endl;

        STUDENT copy(student); // Вызываем конструктор копирования

        cout << "\nКопия студента:" << endl;
        cout << copy;

        STUDENT another; // Создаем еще один объект
        another = student; // Проверяем перегруженный оператор присваивания

        cout << "\nРезультат присваивания:" << endl;
        cout << another;
    }
    catch (const MyException& error) // Обрабатываем собственные исключения
    {
        cout << "Ошибка: " << error.getMessage() << endl;
        return 1;
    }

    return 0; // Успешное завершение программы
}