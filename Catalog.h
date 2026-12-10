#pragma once
#include "Price.h"

class Catalog
{
private:
    PRICE** items;
    int count;
    int capacity;
    void resize();
    void swap(Catalog& other);
    void sortByShop();

public:
    Catalog();
    explicit Catalog(int capacity);
    Catalog(const Catalog& other);
    ~Catalog();
    Catalog& operator=(const Catalog& other);

    int getCount() const;
    int getCapacity() const;
    const PRICE& get(int index) const;
    void insert(const PRICE& item, int position);
    void remove(int index);
    void replace(int index, const PRICE& item);
    void printAll() const;
    void findShop(const std::string& shop) const;
    void clear();
};
