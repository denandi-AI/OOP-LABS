#include <iostream>
#include <string>
#include <memory>
#include <stdexcept>
#include <climits>
#ifdef _WIN32
#include <windows.h>
#endif
#if defined(_MSC_VER) && defined(_DEBUG)
#include <crtdbg.h>
#endif

using namespace std;

// Базовый класс
class Person {
protected:
    string name;
    int age;
    void print(const string& type) const {
        cout << type << ": " << name << ", возраст: " << age << '\n';
    }
public:
    Person(const string& n, int a) : name(n), age(a) {}
    virtual void show() const = 0;
    virtual ~Person() = default;
};

class Preschooler : public Person {
public:
    using Person::Person;
    void show() const override { print("Дошкольник"); }
};

class Schoolchild : public Person {
public:
    using Person::Person;
    void show() const override { print("Школьник"); }
};

class Student : public Person {
public:
    using Person::Person;
    void show() const override { print("Студент"); }
};

class Worker : public Person {
public:
    using Person::Person;
    void show() const override { print("Работающий"); }
};

// Шаблонный массив указателей
template <typename T>
class PointerArray {
    T** data;
    int capacity;
    int count = 0;
public:
    explicit PointerArray(int n) : data(nullptr), capacity(n) {
        if (n <= 0) throw invalid_argument("Неверный размер массива");
        data = new T*[n]{};
    }

    PointerArray(const PointerArray&) = delete;
    PointerArray& operator=(const PointerArray&) = delete;

    void add(unique_ptr<T> obj) {
        if (count == capacity)
            throw length_error("Массив заполнен");
        if (!obj) throw invalid_argument("Пустой указатель");
        data[count++] = obj.release();
    }

    T* operator[](int index) const {
        if (index < 0 || index >= count)
            throw out_of_range("Индекс за пределами массива");
        return data[index];
    }

    int size() const { return count; }

    ~PointerArray() {
        for (int i = 0; i < count; ++i) delete data[i];
        delete[] data;
    }
};

// Независимый класс для проверки шаблона
class Book {
    string title;
public:
    explicit Book(const string& t) : title(t) {}
    void show() const { cout << "Книга: " << title << '\n'; }
};

// Проверка переполнения до сложения
int checkedAdd(int a, int b) {
    if ((b > 0 && a > INT_MAX - b) ||
        (b < 0 && a < INT_MIN - b))
        throw overflow_error("Результат не помещается в int");
    return a + b;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    {
        PointerArray<Person> people(4);
        people.add(make_unique<Preschooler>("Маша", 5));
        people.add(make_unique<Schoolchild>("Иван", 12));
        people.add(make_unique<Student>("Алексей", 20));
        people.add(make_unique<Worker>("Ольга", 35));

        cout << "=== Массив людей ===\n";
        for (int i = 0; i < people.size(); ++i)
            people[i]->show();

        PointerArray<Book> books(2);
        books.add(make_unique<Book>("Война и мир"));
        books.add(make_unique<Book>("Преступление и наказание"));

        cout << "\n=== Массив книг ===\n";
        for (int i = 0; i < books.size(); ++i)
            books[i]->show();

        cout << "\n=== Проверка исключений ===\n";
        try {
            people[4]->show();
        } catch (const out_of_range& e) {
            cout << "out_of_range: " << e.what() << '\n';
        }

        cout << "10 + 20 = " << checkedAdd(10, 20) << '\n';
        try {
            checkedAdd(INT_MAX, 1);
        } catch (const overflow_error& e) {
            cout << "overflow_error: " << e.what() << '\n';
        }
    }
    cout << "\nХранилища уничтожены.\n";
#if defined(_MSC_VER) && defined(_DEBUG)
    bool leaks = _CrtDumpMemoryLeaks() != 0;
    cout << (leaks ? "Обнаружены утечки памяти.\n"
                   : "Утечки памяти не обнаружены.\n");
#endif
    return 0;
}
