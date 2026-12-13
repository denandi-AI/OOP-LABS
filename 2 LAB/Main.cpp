#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// ---------- Базовый класс: издание ----------
class Publication {
protected:
    string title;
    float price;

public:
    Publication() : price(0.0f) {}

    void getdata() {
        cout << "Введите название: ";
        getline(cin, title);
        cout << "Введите цену: ";
        cin >> price;
    }

    void putdata() const {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << endl;
    }
};

// ---------- Базовый класс: продажи ----------
class Sales {
protected:
    float sales[3];

public:
    Sales() {
        for (int i = 0; i < 3; ++i)
            sales[i] = 0.0f;
    }

    void getdata() {
        cout << "Введите продажи за 3 месяца:" << endl;
        for (int i = 0; i < 3; ++i) {
            cout << "Месяц " << i + 1 << ": ";
            cin >> sales[i];
        }
        cin.ignore();
    }

    void putdata() const {
        cout << "Продажи за 3 месяца: ";
        for (int i = 0; i < 3; ++i) {
            cout << sales[i];
            if (i != 2) cout << ", ";
        }
        cout << endl;
    }
};

// ---------- Книга ----------
class Book : public Publication, public Sales {
private:
    int pages;

public:
    Book() : pages(0) {}

    void getdata() {
        Publication::getdata();
        cout << "Введите количество страниц: ";
        cin >> pages;
        Sales::getdata();
    }

    void putdata() const {
        Publication::putdata();
        cout << "Количество страниц: " << pages << endl;
        Sales::putdata();
    }
};

// ---------- Аудиокнига ----------
class Type : public Publication, public Sales {
private:
    int minutes;

public:
    Type() : minutes(0) {}

    void getdata() {
        Publication::getdata();
        cout << "Введите время записи (минут): ";
        cin >> minutes;
        Sales::getdata();
    }

    void putdata() const {
        Publication::putdata();
        cout << "Время записи: " << minutes << " мин." << endl;
        Sales::putdata();
    }
};

// ---------- Главная функция ----------
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Book b;
    Type t;

    cout << "=== Ввод данных о книге ===" << endl;
    b.getdata();

    cout << "\n=== Ввод данных об аудиокниге ===" << endl;
    t.getdata();

    cout << "\n=== Данные о книге ===" << endl;
    b.putdata();

    cout << "\n=== Данные об аудиокниге ===" << endl;
    t.putdata();

    return 0;
}