#include "MyException.h"

MyException::MyException()
{
    message = "Неизвестная ошибка";
    cout << "MyException: конструктор по умолчанию" << endl;
}

MyException::MyException(const string& message)
{
    this->message = message;
    cout << "MyException: конструктор с параметром" << endl;
}

MyException::MyException(const MyException& other)
{
    message = other.message;
    cout << "MyException: конструктор копирования" << endl;
}

MyException::~MyException()
{
    cout << "MyException: деструктор" << endl;
}

void MyException::setMessage(const string& message)
{
    this->message = message;
}

string MyException::getMessage() const
{
    return message;
}

MyException& MyException::operator=(const MyException& other)
{
    if (this != &other) // Проверка на самоприсваивание
        message = other.message;

    return *this;
}