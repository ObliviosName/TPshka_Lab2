#include "Catalog.h"
#include "TextUtils.h"
#include <stdexcept>
using namespace std;

Catalog::Catalog() : items(new PRICE*[2]), count(0), capacity(2)
{
    cout << "Catalog: конструктор без параметров\n";
}

Catalog::Catalog(int capacity) : items(nullptr), count(0), capacity(capacity)
{
    if (capacity <= 0 || capacity > 100000)
        throw invalid_argument("Некорректная вместимость");
    items = new PRICE*[capacity];
    cout << "Catalog: конструктор с параметрами\n";
}

Catalog::Catalog(const Catalog& other)
    : items(new PRICE*[other.capacity]), count(0), capacity(other.capacity)
{
    try
    {
        while (count < other.count)
        {
            items[count] = new PRICE(*other.items[count]);
            ++count;
        }
    }
    catch (...)
    {
        clear();
        delete[] items;
        throw;
    }
    cout << "Catalog: конструктор копирования\n";
}

Catalog::~Catalog()
{
    clear();
    delete[] items;
    cout << "Catalog: деструктор\n";
}

void Catalog::swap(Catalog& other)
{
    PRICE** p = items; items = other.items; other.items = p;
    int n = count; count = other.count; other.count = n;
    n = capacity; capacity = other.capacity; other.capacity = n;
}

Catalog& Catalog::operator=(const Catalog& other)
{
    if (this != &other)
    {
        Catalog copy(other);
        swap(copy);
    }
    return *this;
}

int Catalog::getCount() const { return count; }
int Catalog::getCapacity() const { return capacity; }

const PRICE& Catalog::get(int index) const
{
    if (index < 0 || index >= count)
        throw out_of_range("Неверный номер товара");
    return *items[index];
}

void Catalog::resize()
{
    if (capacity >= 100000) throw runtime_error("Каталог заполнен");
    int newCapacity = capacity * 2;
    if (newCapacity > 100000) newCapacity = 100000;
    PRICE** next = new PRICE*[newCapacity];
    for (int i = 0; i < count; ++i) next[i] = items[i];
    delete[] items;
    items = next;
    capacity = newCapacity;
}

void Catalog::sortByShop()
{
    // Устойчивая сортировка вставками: равные магазины не меняются местами.
    for (int i = 1; i < count; ++i)
    {
        PRICE* key = items[i];
        int j = i;
        while (j > 0 && compareNames(items[j - 1]->getShop(), key->getShop()) > 0)
        {
            items[j] = items[j - 1];
            --j;
        }
        items[j] = key;
    }
}

void Catalog::insert(const PRICE& item, int position)
{
    if (position < 0 || position > count)
        throw out_of_range("Неверная позиция добавления");
    if (count == capacity) resize();
    PRICE* copy = new PRICE(item);
    for (int i = count; i > position; --i) items[i] = items[i - 1];
    items[position] = copy;
    ++count;
    sortByShop();
}

void Catalog::remove(int index)
{
    get(index); // Проверка границ.
    delete items[index];
    for (int i = index; i < count - 1; ++i) items[i] = items[i + 1];
    items[--count] = nullptr;
}

void Catalog::replace(int index, const PRICE& item)
{
    get(index);
    PRICE* copy = new PRICE(item);
    delete items[index];
    items[index] = copy;
    sortByShop();
}

void Catalog::printAll() const
{
    if (count == 0) cout << "Каталог пуст\n";
    for (int i = 0; i < count; ++i)
        cout << "\nТовар №" << i + 1 << '\n' << *items[i];
}

void Catalog::findShop(const string& shop) const
{
    bool found = false;
    for (int i = 0; i < count; ++i)
    {
        if (compareNames(items[i]->getShop(), shop) == 0)
        {
            cout << *items[i] << '\n';
            found = true;
        }
    }
    if (!found) cout << "Такого магазина в каталоге нет\n";
}

void Catalog::clear()
{
    for (int i = 0; i < count; ++i) delete items[i];
    count = 0;
}
