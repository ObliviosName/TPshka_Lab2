#include "Catalog.h"
#include "TextProcessor.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

string inputLine(const char* prompt)
{
    cout << prompt;
    string line;
    if (!getline(cin, line)) throw runtime_error("Ввод завершен");
    if (line.find_first_not_of(" \t\r\n") == string::npos)
        throw invalid_argument("Поле не может быть пустым");
    return line;
}

int inputNumber(const char* prompt)
{
    istringstream stream(inputLine(prompt));
    int number;
    char extra;
    if (!(stream >> number) || (stream >> extra))
        throw invalid_argument("Введите целое число");
    return number;
}

void inputPrice(PRICE& item)
{
    cout << "Введите по одной строке: название товара, магазин, цену (через точку).\n";
    if (!(cin >> item))
    {
        if (cin.eof()) throw runtime_error("Ввод завершен");
        cin.clear();
        throw invalid_argument("Некорректные данные товара");
    }
}

void menu()
{
    cout << "\n===== КАТАЛОГ ТОВАРОВ =====\n"
         << "1. Добавить товар на позицию\n"
         << "2. Удалить товар\n"
         << "3. Показать все товары\n"
         << "4. Редактировать товар\n"
         << "5. Найти товары по магазину\n"
         << "6. Обработать текстовый файл\n"
         << "7. Очистить каталог\n"
         << "0. Выход\n";
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    Catalog catalog;
    while (true)
    {
        try
        {
            menu();
            int choice = inputNumber("Выберите действие: ");
            if (choice == 0) break;
            switch (choice)
            {
            case 1:
            {
                cout << "Допустимые позиции: 1–" << catalog.getCount() + 1 << '\n';
                int position = inputNumber("Позиция: ");
                if (position < 1 || position > catalog.getCount() + 1)
                    throw out_of_range("Неверная позиция добавления");
                PRICE item;
                inputPrice(item);
                catalog.insert(item, position - 1);
                cout << "Товар добавлен. Каталог отсортирован по магазинам.\n";
                break;
            }
            case 2:
            {
                catalog.printAll();
                int index = inputNumber("Номер товара: ");
                if (index < 1) throw out_of_range("Неверный номер товара");
                catalog.remove(index - 1);
                cout << "Товар удален\n";
                break;
            }
            case 3:
                catalog.printAll();
                break;
            case 4:
            {
                catalog.printAll();
                int index = inputNumber("Номер товара: ");
                if (index < 1) throw out_of_range("Неверный номер товара");
                PRICE item(catalog.get(index - 1));
                cout << "1. Название товара\n2. Магазин\n3. Цена\n4. Все поля\n";
                int field = inputNumber("Какое поле изменить: ");
                if (field == 1) item.setName(inputLine("Новое название: "));
                else if (field == 2) item.setShop(inputLine("Новый магазин: "));
                else if (field == 3)
                {
                    istringstream stream(inputLine("Новая цена: "));
                    double value; char extra;
                    if (!(stream >> value) || (stream >> extra))
                        throw invalid_argument("Некорректная цена");
                    item.setPrice(value);
                }
                else if (field == 4) inputPrice(item);
                else throw invalid_argument("Неверный номер поля");
                catalog.replace(index - 1, item);
                cout << "Товар изменен. Каталог отсортирован.\n";
                break;
            }
            case 5:
                catalog.findShop(inputLine("Название магазина: "));
                break;
            case 6:
                processFile(inputLine("Имя файла: "));
                break;
            case 7:
                catalog.clear();
                cout << "Каталог очищен\n";
                break;
            default:
                throw invalid_argument("Неверный пункт меню");
            }
        }
        catch (const exception& error)
        {
            cout << "Ошибка: " << error.what() << '\n';
            if (cin.eof()) break;
        }
    }
    return 0;
}
