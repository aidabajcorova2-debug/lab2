#include "TextProcessor.h"
#include "MyException.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

string readFile(const string& filename)
{
    ifstream file(filename, ios::binary); // Открываем файл для чтения

    if (!file.is_open())
        throw MyException("Не удалось открыть файл");

    ostringstream buffer; // Создаем выходной строковый поток

    buffer << file.rdbuf(); // Записываем содержимое файла в строковый поток

    file.close(); // Закрываем файл

    return buffer.str(); // Возвращаем текст файла
}

string swapWords(const string& text)
{
    istringstream input(text); // Создаем входной строковый поток
    ostringstream output; // Создаем выходной строковый поток

    string first;
    string second;
    string separator;

    char symbol;

    while (input.peek() != EOF)
    {
        if (isspace(static_cast<unsigned char>(input.peek())))
        {
            input.get(symbol);
            output << symbol; // Сохраняем пробельные символы
            continue;
        }

        first.clear();
        second.clear();
        separator.clear();

        while (input.peek() != EOF &&
               !isspace(static_cast<unsigned char>(input.peek())))
        {
            input.get(symbol);
            first += symbol; // Считываем первое слово
        }

        while (input.peek() != EOF &&
               isspace(static_cast<unsigned char>(input.peek())))
        {
            input.get(symbol);
            separator += symbol; // Сохраняем разделитель между словами
        }

        while (input.peek() != EOF &&
               !isspace(static_cast<unsigned char>(input.peek())))
        {
            input.get(symbol);
            second += symbol; // Считываем второе слово
        }

        if (second.empty())
        {
            output << first << separator; // Оставляем последнее непарное слово
        }
        else
        {
            output << second << separator << first; // Меняем слова местами
        }
    }

    return output.str(); // Возвращаем обработанный текст
}

void processFile()
{
    string filename;

    cout << "Введите имя текстового файла: ";

    if (!getline(cin, filename))
        throw MyException("Ошибка ввода имени файла");

    if (filename.empty())
        throw MyException("Имя файла не может быть пустым");

    string text = readFile(filename); // Считываем исходный текст

    if (text.empty())
    {
        cout << "Файл пуст" << endl;
        return;
    }

    cout << "\nИсходный текст:" << endl;
    cout << text << endl;

    string result = swapWords(text); // Переставляем соседние слова

    cout << "\nОбработанный текст:" << endl;
    cout << result << endl;
}