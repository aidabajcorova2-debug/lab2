#ifndef TEXTPROCESSOR_H
#define TEXTPROCESSOR_H

#include <string>

using namespace std;

string readFile(const string& filename); // Чтение текста из файла

string swapWords(const string& text); // Перестановка соседних слов

void processFile(); // Обработка файла и вывод результата на экран

#endif