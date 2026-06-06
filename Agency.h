#include "Property.h"

class Agency {
private:
    vector<Property*> database;

public:
    Agency() {}
    ~Agency() {
        clearDatabase();
    }

    void clearDatabase() {
        for (size_t i = 0; i < database.size(); ++i) {
            delete database[i];
        }
        database.clear();
    }

    void addProperty(Property* prop) {
        if (prop != nullptr) {
            database.push_back(prop);
        }
    }

    void removeProperty(size_t index) {
        if (index >= database.size()) throw NotFoundException("Об'єкта з таким номером не існує!");
        delete database[index];
        database.erase(database.begin() + index);
    }
    
    void showAll() const {
        if (database.empty()) {
            cout << "База нерухомості порожня.\n";
            return;
        }
        for (size_t i = 0; i < database.size(); ++i) {
            cout << i + 1 << ". " << *database[i] << endl;
        }
    }

    void editProperty(size_t index) {
        if (index >= database.size()) throw NotFoundException("Немає об'єкта для редагування!");
        
        cout << "Редагування основних полів:\n";
        string addr; double ar, pr;
        cout << "Нова адреса: "; cin.ignore(); getline(cin, addr);
        cout << "Нова площа: "; cin >> ar;
        cout << "Нова ціна: "; cin >> pr;

        database[index]->setAddress(addr);
        database[index]->setArea(ar);
        database[index]->setPrice(pr);
        
        cout << "Редагування специфічних полів:\n";
        database[index]->editFields();
        cout << "Об'єкт успішно відредаговано!\n";
    }

    void searchByType(const string& type) const {
        bool found = false;
        for (size_t i = 0; i < database.size(); ++i) {
            if (database[i]->getType() == type) {
                cout << *database[i] << endl;
                found = true;
            }
        }
        if (!found) cout << "Нерухомості типу " << type << " не знайдено.\n";
    }
    
    void sortByPrice() {
        sort(database.begin(), database.end(), [](const Property* a, const Property* b) {
            return *a < *b;
        });
        cout << "Базу успішно відсортовано за зростанням ціни!\n";
    }
    
    void saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) throw RealEstateException("Не вдалося відкрити файл для запису!");
        
        for (size_t i = 0; i < database.size(); ++i) {
            file << database[i]->toFileFormat() << "\n";
        }
        file.close();
        cout << "Дані успішно збережено у файл " << filename << "\n";
    }
    
    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) return;
        clearDatabase();
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string type, addr, token;
            double ar, pr;

            getline(ss, type, ';');
            getline(ss, addr, ';');
            getline(ss, token, ';'); ar = stod(token);
            getline(ss, token, ';'); pr = stod(token);

            if (type == "Apartment") {
                int rooms, floor;
                getline(ss, token, ';'); rooms = stoi(token);
                getline(ss, token, ';'); floor = stoi(token);
                database.push_back(new Apartment(addr, ar, pr, rooms, floor));
            } 
            else if (type == "House") {
                int floors; bool yard;
                getline(ss, token, ';'); floors = stoi(token);
                getline(ss, token, ';'); yard = (stoi(token) != 0);
                database.push_back(new House(addr, ar, pr, floors, yard));
            } 
            else if (type == "Office") {
                string officeType; bool rent;
                getline(ss, officeType, ';');
                getline(ss, token, ';'); rent = (stoi(token) != 0);
                database.push_back(new Office(addr, ar, pr, officeType, rent));
            }
        }
        file.close();
        cout << "Дані успішно завантажено з файлу!\n";
    }
};