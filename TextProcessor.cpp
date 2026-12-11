#include "TextProcessor.h"
#include "TextUtils.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
using namespace std;

static bool startsWithOneLetter(const string& sentence)
{
    istringstream stream(sentence);
    string token;
    while (stream >> token)
    {
        size_t pos = 0;
        while (pos < token.size())
        {
            unsigned c = nextChar(token, pos);
            if (!isLetter(c) && !isDigit(c)) continue;
            if (!isLetter(c)) return false;
            int letters = 1;
            while (pos < token.size())
            {
                c = nextChar(token, pos);
                if (!isLetter(c) && !isDigit(c)) break;
                ++letters;
            }
            return letters == 1;
        }
    }
    return false;
}

static bool isEnd(char c)
{
    return c == '.' || c == '!' || c == '?';
}

static void printGroup(const string& text, bool firstGroup)
{
    size_t start = 0;
    while (start < text.size())
    {
        start = text.find_first_not_of(" \t\r\n", start);
        if (start == string::npos) break;
        size_t end = start;
        while (end < text.size() && !isEnd(text[end])) ++end;
        while (end < text.size() && isEnd(text[end])) ++end;
        // Закрывающие кавычки и скобки относятся к текущему предложению.
        while (end < text.size())
        {
            if (text[end] == '"' || text[end] == ')' || text[end] == ']') ++end;
            else if (text.compare(end, 2, "»") == 0) end += 2;
            else break;
        }
        string sentence = text.substr(start, end - start);
        size_t last = sentence.find_last_not_of(" \t\r\n");
        if (last != string::npos) sentence.erase(last + 1);
        if (!sentence.empty() && startsWithOneLetter(sentence) == firstGroup)
            cout << sentence << '\n';
        start = end;
    }
}

void processFile(const string& filename)
{
    ifstream file(filename.c_str(), ios::binary);
    if (!file) throw runtime_error("Не удалось открыть файл: " + filename);
    ostringstream buffer;
    buffer << file.rdbuf();
    if (file.bad() || buffer.bad()) throw runtime_error("Ошибка чтения файла");
    string text = buffer.str();
    if (text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);
    if (text.find_first_not_of(" \t\r\n") == string::npos)
    {
        cout << "Файл пуст\n";
        return;
    }
    cout << "\nРезультат обработки файла:\n";
    printGroup(text, true);
    printGroup(text, false);
}
