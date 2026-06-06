#include "RealEstateException.h"

class Property {
protected:
    string address;
    double area;
    double price;
    static int totalPropertiesCreated;

public:
    Property(string addr, double ar, double pr) : address(addr) {
        if (ar <= 0) throw InvalidDataException("Площа не може бути нульовою або від'ємною!");
        if (pr <= 0) throw InvalidDataException("Ціна не може бути нульовою або від'ємною!");
        area = ar;
        price = pr;
        totalPropertiesCreated++;
    }
    
    virtual ~Property() {}
    virtual void print(ostream& os) const = 0;
    virtual string getType() const = 0;
    virtual string toFileFormat() const = 0;
    virtual void editFields() = 0;
    string getAddress() const { return address; }
    void setAddress(string addr) { address = addr; }
    
    double getArea() const { return area; }
    void setArea(double ar) { 
        if (ar <= 0) throw InvalidDataException("Некоректна площа!");
        area = ar; 
    }
    
    double getPrice() const { return price; }
    void setPrice(double pr) { 
        if (pr <= 0) throw InvalidDataException("Некоректна ціна!");
        price = pr; 
    }
    
    static int getTotalPropertiesCreated() {
        return totalPropertiesCreated;
    }
    bool operator<(const Property& other) const {
        return this->price < other.price;
    }
    friend ostream& operator<<(ostream& os, const Property& prop) {
        prop.print(os);
        return os;
    }
};

int Property::totalPropertiesCreated = 0;

class Apartment : public Property {
private:
    int rooms;
    int floor;

public:
    Apartment(string addr, double ar, double pr, int r, int f) 
        : Property(addr, ar, pr), rooms(r), floor(f) {
        if (r <= 0 || f <= 0) throw InvalidDataException("Кімнати та поверх мають бути > 0!");
    }

    string getType() const override { return "Apartment"; }

    void print(ostream& os) const override {
        os << "[Квартира] Адреса: " << address << " | Площа: " << area 
           << " кв.м | Ціна: $" << price << " | Кімнат: " << rooms << " | Поверх: " << floor;
    }

    string toFileFormat() const override {
        return "Apartment;" + address + ";" + to_string(area) + ";" + to_string(price) + ";" + to_string(rooms) + ";" + to_string(floor);
    }

    void editFields() override {
        cout << "Введіть нову кількість кімнат: "; cin >> rooms;
        cout << "Введіть новий поверх: "; cin >> floor;
    }
};

class House : public Property {
private:
    int floors;
    bool hasYard;

public:
    House(string addr, double ar, double pr, int f, bool yard) 
        : Property(addr, ar, pr), floors(f), hasYard(yard) {
        if (f <= 0) throw InvalidDataException("Поверховість будинку має бути > 0!");
    }

    string getType() const override { return "House"; }

    void print(ostream& os) const override {
        os << "[Будинок] Адреса: " << address << " | Площа: " << area 
           << " кв.м | Ціна: $" << price << " | Поверхів: " << floors << " | Двір: " << (hasYard ? "Є" : "Немає");
    }

    string toFileFormat() const override {
        return "House;" + address + ";" + to_string(area) + ";" + to_string(price) + ";" + to_string(floors) + ";" + to_string(hasYard);
    }

    void editFields() override {
        cout << "Введіть нову поверховість: "; cin >> floors;
        cout << "Чи є двір? (1 - так, 0 - ні): "; cin >> hasYard;
    }
};

class Office : public Property {
private:
    string officeType;
    bool isRent;

public:
    Office(string addr, double ar, double pr, string type, bool rent) 
        : Property(addr, ar, pr), officeType(type), isRent(rent) {}

    string getType() const override { return "Office"; }

    void print(ostream& os) const override {
        os << "[Офіс] Адреса: " << address << " | Площа: " << area 
           << " кв.м | Ціна/Оренда: $" << price << " | Тип: " << officeType << " | Статус: " << (isRent ? "Оренда" : "Продаж");
    }

    string toFileFormat() const override {
        return "Office;" + address + ";" + to_string(area) + ";" + to_string(price) + ";" + officeType + ";" + to_string(isRent);
    }

    void editFields() override {
        cout << "Введіть новий тип офісу: "; cin.ignore(); getline(cin, officeType);
        cout << "Це оренда? (1 - так, 0 - ні): "; cin >> isRent;
    }
};