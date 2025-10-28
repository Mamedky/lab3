#include <iostream>
#include <vector>
#include <string.h>
#include <fstream>
#include <stdio.h>
#include <stdlib.h>

using namespace std;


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
        checkNumber = 0;
    }

    //добавляем напиток d в текущий заказ
    void addDrink(Drink d) {
        selectedDrinks.push_back(d);
    }

    //очистка выбранных напитков
    void clear() {
        selectedDrinks.clear();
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
        cout << "\n Чек сохранён в файл " << fileName << endl;
    }
};

int main()
{
    system ("chcp 1251");
    Menu menu;
    menu.showMenu();

    Order order;
    order.addDrink(menu.drinks[0]);  // Кола
    order.addDrink(menu.drinks[2]);  // Газированная вода
    order.showSelected();
    order.createCheck();
    return 0;
}
