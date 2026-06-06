/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include "Agency.h"

int main()
{
    Agency agency;
    agency.loadFromFile("database.txt");

    int choice;
    do {
        cout << "\n--- МЕНЮ АГЕНТСТВА НЕРУХОМОСТІ ---\n";
        cout << "1. Показати всі об'єкти\n";
        cout << "2. Додати нерухомість\n";
        cout << "3. Видалити нерухомість за номером\n";
        cout << "4. Редагувати нерухомість за номером\n";
        cout << "5. Пошук за типом\n";
        cout << "6. Сортувати за ціною\n";
        cout << "7. Показати статистику створених об'єктів \n";
        cout << "8. Зберегти дані у файл\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        try {
            switch (choice) {
                case 1:
                    agency.showAll();
                    break;
                case 2: {
                    int typeChoice;
                    cout << "Оберіть тип: 1-Квартира, 2-Будинок, 3-Офіс: ";
                    cin >> typeChoice;
                    
                    string addr; double ar, pr;
                    cout << "Адреса: "; cin.ignore(); getline(cin, addr);
                    cout << "Площа (кв.м): "; cin >> ar;
                    cout << "Ціна ($): "; cin >> pr;

                    if (typeChoice == 1) {
                        int r, f;
                        cout << "Кількість кімнат: "; cin >> r;
                        cout << "Поверх: "; cin >> f;
                        agency.addProperty(new Apartment(addr, ar, pr, r, f));
                    } else if (typeChoice == 2) {
                        int f; bool y;
                        cout << "Поверховість будинку: "; cin >> f;
                        cout << "Наявність двору (1-так, 0-ні): "; cin >> y;
                        agency.addProperty(new House(addr, ar, pr, f, y));
                    } else if (typeChoice == 3) {
                        string t; bool r;
                        cout << "Тип офісу: "; cin.ignore(); getline(cin, t);
                        cout << "Оренда? (1-так, 0-ні): "; cin >> r;
                        agency.addProperty(new Office(addr, ar, pr, t, r));
                    } else {
                        throw InvalidDataException("Неіснуючий тип нерухомості!");
                    }
                    cout << "Об'єкт успішно додано.\n";
                    break;
                }
                case 3: {
                    agency.showAll();
                    cout << "Введіть номер об'єкта для видалення: ";
                    size_t idx; cin >> idx;
                    agency.removeProperty(idx - 1);
                    break;
                }
                case 4: {
                    agency.showAll();
                    cout << "Введіть номер об'єкта для редагування: ";
                    size_t idx; cin >> idx;
                    agency.editProperty(idx - 1);
                    break;
                }
                case 5: {
                    int t;
                    cout << "Який тип шукаємо? (1-Квартира, 2-Будинок, 3-Офіс): ";
                    cin >> t;
                    if (t == 1) agency.searchByType("Apartment");
                    else if (t == 2) agency.searchByType("House");
                    else if (t == 3) agency.searchByType("Office");
                    break;
                }
                case 6:
                    agency.sortByPrice();
                    break;
                case 7:
                    cout << "Загальна кількість об'єктів нерухомості, створених за сесію: " 
                         << Property::getTotalPropertiesCreated() << endl;
                    break;
                case 8:
                    agency.saveToFile("database.txt");
                    break;
                case 0:
                    agency.saveToFile("database.txt");
                    cout << "Роботу програми завершено. Пам'ять звільнено.\n";
                    break;
                default:
                    cout << "Невідома команда.\n";
            }
        } 
        catch (const RealEstateException& ex) {
            cout << "\n[ПЕРЕХОПЛЕНО ВИКЛЮЧЕННЯ]: " << ex.what() << "\nОперацію скасовано.\n";
        }
        catch (const exception& ex) {
            cout << "\n[Системна помилка]: " << ex.what() << endl;
        }

    } while (choice != 0);

    return 0;
}