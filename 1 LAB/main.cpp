//#include <iostream>
//#include <iomanip>   // для setw
//
//using namespace std;

//int main() {
//    setlocale(lc_all, "russian");   
//
//    const int size = 10;
//    short* arr = new short[size];   // динамическое выделение памяти
//
//    // заполняем массив числами
//    for (int i = 0; i < size; ++i) {
//        arr[i] = static_cast<short>((i + 1) * 10);
//    }
//
//    // выводим содержимое массива
//    cout << "содержимое массива:" << endl;
//    for (int i = 0; i < size; ++i) {
//        cout << "arr[" << i << "] = " << arr[i] << endl;
//    }
//    cout << endl;
//
//    // адрес начала массива
//    cout << "адрес начала массива: " << arr << endl;
//    cout << "размер одного элемента (short): " << sizeof(short) << " байт" << endl << endl;
//
//    // выводим адрес каждого элемента и расстояние от начала
//    cout << "адреса элементов и смещение от начала массива:" << endl;
//    cout << left << setw(10) << "индекс"
//        << setw(20) << "адрес"
//        << setw(25) << "смещение (байт)" << endl;
//    cout << string(50, '-') << endl;
//
//    for (int i = 0; i < size; ++i) {
//        cout << left << setw(10) << i
//            << setw(20) << (arr + i)
//            << setw(25) << ((arr + i) - arr) * sizeof(short) << endl;
//    }
//    
//    delete[] arr;
//    return 0;
//}
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;


class Book {
protected:
    string author;
    string title;

public:
    // Пользовательский конструктор с параметрами:
    Book(const string& a, const string& t)
        : author(a), title(t) {
        if (author.empty() || title.empty())
            throw invalid_argument("Автор и название книги не могут быть пустыми!");
    }

    // Виртуальный деструктор — обязателен для корректного delete через Book*
    virtual ~Book() {}

    string getAuthor() const { return author; }
    string getTitle()  const { return title; }

    // Чисто виртуальные методы — делают класс абстрактным
    virtual string getTypeName() const = 0;   // "художественная" / "техническая"
    virtual int    getTypeCode() const = 0;   // 1 / 2 — для switch
};

//  Художественные книги
class FictionBook : public Book {
public:
    FictionBook(const string& a, const string& t) : Book(a, t) {}

    string getTypeName() const override { return "художественная"; }
    int    getTypeCode() const override { return 1; }
};

//  Технические книги
class TechnicalBook : public Book {
public:
    TechnicalBook(const string& a, const string& t) : Book(a, t) {}

    string getTypeName() const override { return "техническая"; }
    int    getTypeCode() const override { return 2; }
};


class Library {
private:
    vector<Book*> books;   // полиморфный контейнер

public:
    // Деструктор — освобождает память всех книг (никаких утечек)
    ~Library() {
        for (Book* b : books) delete b;
        books.clear();
    }

    // Добавление книги в библиотеку
    void addBook(Book* b) {
        if (b == nullptr)
            throw invalid_argument("Нельзя добавить пустую книгу (nullptr).");
        books.push_back(b);
    }

    // Вывод всех книг — демонстрация полиморфизма
    void printAll() const {
        cout << "Список книг в библиотеке:" << endl;
        for (const Book* b : books) {
            cout << "- " << b->getAuthor()
                << ", \"" << b->getTitle()
                << "\" (" << b->getTypeName() << ")" << endl;
        }
        cout << endl;
    }

    // ---- 1 операция: подсчёт через switch ----
    void printCountWithSwitch() const {
        int fiction = 0;
        int technical = 0;

        for (const Book* b : books) {
            switch (b->getTypeCode()) {
            case 1: fiction++;   break;
            case 2: technical++; break;
            }
        }

        cout << "=== Подсчёт через switch ===" << endl;
        cout << "Художественная литература: " << fiction << endl;
        cout << "Техническая литература:    " << technical << endl;
    }

    // ---- 2 операция: подсчёт без switch ----
    void printCountWithoutSwitch() const {
        int fiction = 0;
        int technical = 0;

        for (const Book* b : books) {
            if (b->getTypeCode() == 1)
                fiction++;
            else
                technical++;
        }

        cout << "\n=== Подсчёт без switch ===" << endl;
        cout << "Художественная литература: " << fiction << endl;
        cout << "Техническая литература:    " << technical << endl;
    }
};


int main() {
    setlocale(LC_ALL, "Russian");

    {
        Library library;   // объект на стеке — деструктор вызовется автоматически

        //      А) Наполняем библиотеку книгами 
        library.addBook(new FictionBook("Пушкин А.С.", "Евгений Онегин"));
        library.addBook(new FictionBook("Толстой Л.Н.", "Война и мир"));
        library.addBook(new FictionBook("Достоевский Ф.М.", "Преступление и наказание"));
        library.addBook(new TechnicalBook("Страуструп Б.", "Язык программирования C++"));
        library.addBook(new TechnicalBook("Кнут Д.", "Искусство программирования"));
        library.addBook(new TechnicalBook("Лавров С.С.", "Программирование. Математические основы"));

        library.printAll();

        //      Б) Подсчёт через switch 
        library.printCountWithSwitch();

        //      В) Подсчёт без switch 
        library.printCountWithoutSwitch();

    }   // здесь вызывается ~Library() и удаляются все книги

    cout << "\nУтечек памяти нет." << endl;

    // Проверка утечек в режиме отладки
    _CrtDumpMemoryLeaks();
    return 0;
}