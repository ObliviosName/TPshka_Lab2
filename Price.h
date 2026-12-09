#pragma once
#include <iostream>
#include <string>

class PRICE
{
private:
    std::string name;
    std::string shop;
    double price;

public:
    PRICE();
    PRICE(const std::string& name, const std::string& shop, double price);
    PRICE(const PRICE& other);
    ~PRICE();
    PRICE& operator=(const PRICE& other);

    void setName(const std::string& value);
    void setShop(const std::string& value);
    void setPrice(double value);
    const std::string& getName() const;
    const std::string& getShop() const;
    double getPrice() const;

    friend std::istream& operator>>(std::istream& in, PRICE& item);
    friend std::ostream& operator<<(std::ostream& out, const PRICE& item);
};
