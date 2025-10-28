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

int main()
{
    system ("chcp 1251");
    Menu menu;
    menu.showMenu();
}
