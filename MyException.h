#ifndef MYEXCEPTION_H
#define MYEXCEPTION_H

#include <iostream>
#include <string>

using namespace std;

class MyException
{
private:
    string message;

public:
    MyException();
    MyException(const string& message);
    MyException(const MyException& other);
    ~MyException();

    void setMessage(const string& message);
    string getMessage() const;

    MyException& operator=(const MyException& other);
};

#endif