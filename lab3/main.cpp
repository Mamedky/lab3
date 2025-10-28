#include <iostream>
#include <vector>
#include <string.h>
#include <fstream>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

int loadLastCheckNumber() {                       //Добавлено в2
    ifstream file("lastCheck.txt");
    int num = 0;
    if (file >> num) return num;
    return 0;
}

void saveLastCheckNumber(int num) {              //Добавлено в2
    ofstream file("lastCheck.txt");
    file << num;
}

// Класс напитки (у напитка атрибуты: назвавние и ингредиенты)
class Drink {
public:
    string name;
    string ingredients;

    Drink(string n, string i) {
        name = n;
        ingredients = i;
    }
};

// Класс меню (хранит список напитков и умеет его показывать при помощи метода showMenu)
class Menu {
public:
    vector<Drink> drinks; //объекты типа "напитки" в динамическом массиве, поэтому добавляем эл-ты в конец массива

    //конструктор меню
    Menu() {
        drinks.push_back(Drink("Кола", "Сироп кола, газировка"));
        drinks.push_back(Drink("Спрайт", "Сироп лимон, газировка"));
        drinks.push_back(Drink("Газированная вода", "Газировка"));
        drinks.push_back(Drink("Чай зелёный", "Пакетик зелёного чая, сахар 2 шт, кипяток"));
        drinks.push_back(Drink("Чай чёрный", "Пакетик чёрного чая, сахар 2 шт, кипяток"));
    }

    void showMenu() {
        cout << "\nМеню напитков:\n";
        for (int i = 0; i < drinks.size(); i++) {
            cout << i + 1 << ". " << drinks[i].name << endl;
        }
    }
};

// Класс заказа
class Order {
public:
    vector<Drink> selectedDrinks; //текущий заказ (дин. массив)

    int checkNumber;              //номер чека внутри объекта Order
    Order() {
        checkNumber = loadLastCheckNumber();             //Добавлено в2
    }

    //добавляем напиток d в текущий заказ
    void addDrink(Drink d) {
        selectedDrinks.push_back(d);
    }

    //очистка выбранных напитков
    void clear() {
        selectedDrinks.clear();
    }

    //если пустой заказ
    bool isEmpty() {
        return selectedDrinks.empty();
    }

    //показать выбранные напитки (только названия)
    void showSelected() {
        cout << "\nВаш выбор:\n";
        for (int i = 0; i < selectedDrinks.size(); i++) {
            cout << i + 1 << ". " << selectedDrinks[i].name << endl;
        }
    }

    //создание чека
    void createCheck() {
        checkNumber++;
        string fileName = "check" + to_string(checkNumber) + ".txt";  //как создается имя чека
        ofstream file(fileName);                                     //открываем файловый поток для записи в файл

        file << "Чек №" << checkNumber << endl;
        file << "-------------------------------" << endl;
        //для каждого напитка выводим имя и ингредиенты
        for (int i = 0; i < selectedDrinks.size(); i++) {
            file << selectedDrinks[i].name << " - " << selectedDrinks[i].ingredients << endl;
        }

        file.close();
        saveLastCheckNumber(checkNumber);           //Добавлено в2
        cout << "\n Чек сохранён в файл " << fileName << endl;
    }
};

    void clearConsole() {
    #ifdef _WIN32
        system("cls");   // Windows
    #else
        system("clear"); // Linux / macOS
    #endif
    }

int main()
{
    system ("chcp 1251");
    Menu menu;                 //объект меню типа Меню
    Order order;

    bool running = true;       //для цикла гланого меню (пока 1 -> программа работает)
    while (running) {
        cout << "\nГлавное меню:\n";
        cout << "1. Выбрать напитки\n";
        cout << "2. Выйти\n";
        cout << "Выберите нужный пункт меню (введите число): ";

        int choice;            //для хранения выбора пользователя
        cin >> choice;         //считываем с консоли

        if (choice == 1) {
            clearConsole();  // очистка консоли при входе в выбор
            order.clear();     //убираем предыдущий выбор
            menu.showMenu();

            cout << "\nВведите номер напитка (0 - закончить выбор): ";
            int num;
            while (true) {
                cin >> num;
                if (num == 0) break;
                if (num > 0 && num <= menu.drinks.size()) {
                    order.addDrink(menu.drinks[num - 1]);
                    cout << menu.drinks[num - 1].name << " добавлен(а).\n";
                } else {
                    cout << "Неверный номер, попробуйте снова.\n";
                }
            }

            //если ничего не выбрано — не создаём чек
            if (order.isEmpty()) {
            cout << "\nВы ничего не выбрали. Возврат в главное меню.\n";
            continue;
            }

            // показываем выбранное перед подтверждением
            order.showSelected();
            cout << "\nПодтвердить заказ? (1 - Да, 2 - Нет): ";
            int confirm;
            cin >> confirm;   //считываем ответ

            if (confirm == 1) {
                order.createCheck();
            } else {
                cout << "\nЗаказ отменён.\n";
            }

            // очищаем консоль после любого результата
            cout << "\nНажмите любую клавишу и Enter, чтобы продолжить...";
            string pause;
            cin >> pause;  //жду ввода
            clearConsole();
        }
        else if (choice == 2) {
            cout << "Выход из программы.\n";
            running = false;
}
        else {
            cout << "Неверный пункт меню.\n";
        }
    }

    return 0;
}


