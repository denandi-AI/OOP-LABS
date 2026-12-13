#include <iostream>
#include <string>
#include <vector>
#include <memory>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

class Detail;

template<class T, class... Args>
void create(vector<unique_ptr<Detail>>& storage, Args... args);

class Detail {
protected:
    string name;
    Detail(const string& n) : name(n) {}
    Detail(const Detail&) = default;
    template<class T, class... Args>
    friend void create(vector<unique_ptr<Detail>>& storage,
        Args... args);
public:
    virtual void show() const {
        cout << u8"Деталь: " << name << '\n';
    }
    virtual ~Detail() = default;
};

class Assembly : public Detail {
private:
    int count;
protected:
    Assembly(const string& n, int c) : Detail(n), count(c) {}
    Assembly(const Assembly&) = default;
    template<class T, class... Args>
    friend void create(vector<unique_ptr<Detail>>& storage,
        Args... args);
public:
    void show() const override {
        cout << u8"Сборка: " << name
            << u8", количество деталей: " << count << '\n';
    }
};

template<class T, class... Args>
void create(vector<unique_ptr<Detail>>& storage, Args... args) {
    storage.push_back(unique_ptr<Detail>(new T(args...)));
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    vector<unique_ptr<Detail>> storage;
    create<Detail>(storage, u8"Вал");
    create<Assembly>(storage, u8"Редуктор", 8);
    create<Detail>(storage, u8"Втулка");
    create<Assembly>(storage, u8"Подшипниковый узел", 5);
    for (const auto& obj : storage)
        obj->show();
    storage.clear();
    return 0;
}
