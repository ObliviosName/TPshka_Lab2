#include "Price.h"
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <cmath>
using namespace std;

PRICE::PRICE() : price(0)
{
    cout << "PRICE: конструктор без параметров\n";
}

PRICE::PRICE(const string& name, const string& shop, double price) : price(0)
{
    setName(name);
    setShop(shop);
    setPrice(price);
    cout << "PRICE: конструктор с параметрами\n";
}

PRICE::PRICE(const PRICE& other)
    : name(other.name), shop(other.shop), price(other.price)
{
    cout << "PRICE: конструктор копирования\n";
}

PRICE::~PRICE()
{
    cout << "PRICE: деструктор\n";
}

PRICE& PRICE::operator=(const PRICE& other)
{
    if (this != &other)
    {
        name = other.name;
        shop = other.shop;
        price = other.price;
    }
    return *this;
}

void PRICE::setName(const string& value)
{
    if (value.find_first_not_of(" \t\r\n") == string::npos)
        throw invalid_argument("Название товара не может быть пустым");
    name = value;
}

void PRICE::setShop(const string& value)
{
    if (value.find_first_not_of(" \t\r\n") == string::npos)
        throw invalid_argument("Название магазина не может быть пустым");
    shop = value;
}

void PRICE::setPrice(double value)
{
    if (!isfinite(value) || value < 0)
        throw invalid_argument("Цена должна быть неотрицательным числом");
    price = value;
}

const string& PRICE::getName() const { return name; }
const string& PRICE::getShop() const { return shop; }
double PRICE::getPrice() const { return price; }

istream& operator>>(istream& in, PRICE& item)
{
    string name, shop, line;
    if (!getline(in, name) || !getline(in, shop) || !getline(in, line))
        return in;

    istringstream number(line);
    double price;
    char extra;
    if (!(number >> price) || (number >> extra) || !isfinite(price) || price < 0 ||
        name.find_first_not_of(" \t\r\n") == string::npos ||
        shop.find_first_not_of(" \t\r\n") == string::npos)
    {
        in.setstate(ios::failbit);
        return in;
    }
    PRICE temp(name, shop, price);
    item = temp;
    return in;
}

ostream& operator<<(ostream& out, const PRICE& item)
{
    ios::fmtflags flags = out.flags();
    streamsize precision = out.precision();
    out << "Товар: " << item.name << '\n'
        << "Магазин: " << item.shop << '\n'
        << "Цена: " << fixed << setprecision(2) << item.price << " руб.\n";
    out.flags(flags);
    out.precision(precision);
    return out;
}
