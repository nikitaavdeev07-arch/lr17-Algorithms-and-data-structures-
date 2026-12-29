// Project3.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

// ============================================================================
// Лабораторная работа №17. Вариант 1 (продвинутый уровень).
// Мини-система «Зоопарк»: учёт животных, кормление, ветеринарные карты.
//
// Демонстрирует:
//   - наследование и полиморфизм (абстрактный Animal + Dog, Cat, Bird);
//   - контейнер STL vector<unique_ptr<Animal>>;
//   - сортировку (sort с лямбдами) и поиск (find_if, перебор);
//   - текстовую сериализацию в файл и загрузку из файла;
//   - обработку исключений (try-catch-throw, собственные классы);
//   - консольное меню.
// ============================================================================

#include <iostream>   // cin, cout, cerr — консольный ввод/вывод
#include <fstream>    // ofstream, ifstream — файловый ввод/вывод (сериализация)
#include <sstream>    // stringstream (резерв для расширения)
#include <string>     // std::string — работа со строками
#include <vector>     // std::vector — контейнер STL для хранения животных
#include <memory>     // unique_ptr, make_unique — умные указатели (полиморфное владение)
#include <algorithm>  // sort, find_if — алгоритмы STL
#include <stdexcept>  // runtime_error, out_of_range, invalid_argument
#include <iomanip>    // setprecision — форматирование вывода (вес с 1 знаком)
#include <limits>     // numeric_limits — очистка потока ввода

using namespace std;  // для краткости записи (в учебном проекте допустимо)

// ============================================================================
// БЛОК 1. КЛАССЫ ИСКЛЮЧЕНИЙ
// ----------------------------------------------------------------------------
// Иерархия исключений позволяет:
//   - различать типы ошибок (файл / ввод / пустая коллекция);
//   - перехватывать все ошибки зоопарка одним catch (const ZooException&);
//   - добавлять контекст в сообщение (имя файла, детали ввода).
// Все наследуются от std::runtime_error (у него есть what()).
// ============================================================================

// Корень иерархии — базовое исключение зоопарка.
class ZooException : public runtime_error {
public:
    explicit ZooException(const string& msg) : runtime_error(msg) {}
};

// Ошибка открытия файла (используется в saveToFile / loadFromFile).
class FileOpenException : public ZooException {
public:
    explicit FileOpenException(const string& filename)
        : ZooException("Не удалось открыть файл: " + filename) {}
};

// Некорректный ввод данных (не число, пустая строка, неверный диапазон).
class InvalidInputException : public ZooException {
public:
    explicit InvalidInputException(const string& details)
        : ZooException("Некорректный ввод: " + details) {}
};

// Попытка операции над пустой коллекцией.
class EmptyCollectionException : public ZooException {
public:
    EmptyCollectionException()
        : ZooException("Коллекция пуста — операция невозможна") {}
};

// ============================================================================
// БЛОК 2. БАЗОВЫЙ АБСТРАКТНЫЙ КЛАСС Animal
// ----------------------------------------------------------------------------
// protected-поля доступны производным классам, но не извне.
// Чисто виртуальные методы (= 0) делают класс абстрактным и задают интерфейс.
// virtual ~Animal() обязателен для полиморфного удаления через unique_ptr.
// feed() — виртуальный метод с реализацией по умолчанию.
// printInfo() — использует виртуальный getType() (полиморфизм внутри базового).
// ============================================================================

class Animal {
protected:
    string name;      // кличка
    int age;          // возраст (лет)
    double weight;    // вес (кг)
    bool fedToday;    // покормлен ли сегодня

public:
    // Конструктор по умолчанию нужен для десериализации:
    // сначала создаётся «пустой» объект, потом в него читаются данные.
    Animal() : name(""), age(0), weight(0.0), fedToday(false) {}

    // Конструктор с проверками — закрывает требование «некорректный ввод (диапазон)».
    Animal(const string& n, int a, double w)
        : name(n), age(a), weight(w), fedToday(false) {
        if (n.empty()) throw InvalidInputException("имя не может быть пустым");
        if (a < 0)     throw InvalidInputException("возраст не может быть отрицательным");
        if (w <= 0)    throw InvalidInputException("вес должен быть положительным");
    }

    // Виртуальный деструктор — гарантирует вызов деструктора производного класса
    // при удалении через указатель на базовый (unique_ptr<Animal>).
    virtual ~Animal() {}

    // Геттеры
    const string& getName() const { return name; }
    int getAge() const { return age; }
    double getWeight() const { return weight; }
    bool isFedToday() const { return fedToday; }

    // Чисто виртуальные методы — обязательны к переопределению в наследниках.
    virtual void speak() const = 0;                        // издаваемый звук
    virtual string getType() const = 0;                    // вид животного
    virtual void saveToFile(ofstream& out) const = 0;      // сериализация
    virtual void loadFromFile(ifstream& in) = 0;           // десериализация

    // Виртуальный метод с реализацией по умолчанию.
    virtual void feed() {
        if (fedToday) {
            cout << name << " уже покормлен(а) сегодня.\n";
        }
        else {
            fedToday = true;
            cout << name << " покормлен(а).\n";
        }
    }

    // Обычный (но виртуальный) метод, использующий виртуальный getType().
    virtual void printInfo() const {
        cout << "=== " << getType() << " по имени " << name << " ===\n";
        cout << "Возраст: " << age << " лет\n";
        cout << "Вес: " << fixed << setprecision(1) << weight << " кг\n";
        cout << "Покормлен сегодня: " << (fedToday ? "да" : "нет") << "\n";
    }
};

// ============================================================================
// БЛОК 3. ПРОИЗВОДНЫЕ КЛАССЫ Dog, Cat, Bird
// ----------------------------------------------------------------------------
// public-наследование реализует отношение «is a».
// override — компилятор проверяет, что метод действительно переопределяет
// виртуальный метод базового класса (защита от опечаток).
// Специфичные методы (bark/meow/fly) закрывают требование варианта 1.
// saveToFile/loadFromFile — каждый класс сам знает формат своих полей.
// ============================================================================

// ---------------------------- Dog -------------------------------------------
class Dog : public Animal {
private:
    string breed;     // порода

public:
    Dog() : Animal(), breed("") {}

    Dog(const string& n, int a, double w, const string& b)
        : Animal(n, a, w), breed(b) {}

    void speak() const override { cout << name << ": Гав-гав!\n"; }
    string getType() const override { return "Собака"; }

    // Специфичный метод класса Dog
    void bark() const {
        cout << name << " (" << breed << ") громко лает: ГАВ! ГАВ!\n";
    }

    // Расширяет базовую версию: вызывает Animal::printInfo() и добавляет своё поле.
    void printInfo() const override {
        Animal::printInfo();
        cout << "Порода: " << breed << "\n";
    }

    // Формат: тип, имя, возраст, вес, fedToday, порода — по одному на строку.
    void saveToFile(ofstream& out) const override {
        out << "Dog\n" << name << "\n" << age << "\n" << weight << "\n"
            << fedToday << "\n" << breed << "\n";
    }

    // После >> обязательно ignore(), иначе getline прочитает остаток строки.
    void loadFromFile(ifstream& in) override {
        getline(in, name);
        in >> age >> weight >> fedToday;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(in, breed);
    }
};

// ---------------------------- Cat -------------------------------------------
class Cat : public Animal {
private:
    string color;     // окрас

public:
    Cat() : Animal(), color("") {}

    Cat(const string& n, int a, double w, const string& c)
        : Animal(n, a, w), color(c) {}

    void speak() const override { cout << name << ": Мяу-мяу!\n"; }
    string getType() const override { return "Кошка"; }

    // Специфичный метод класса Cat
    void meow() const {
        cout << name << " (" << color << " окрас) мурлычет: Мурр-мяу!\n";
    }

    void printInfo() const override {
        Animal::printInfo();
        cout << "Окрас: " << color << "\n";
    }

    void saveToFile(ofstream& out) const override {
        out << "Cat\n" << name << "\n" << age << "\n" << weight << "\n"
            << fedToday << "\n" << color << "\n";
    }

    void loadFromFile(ifstream& in) override {
        getline(in, name);
        in >> age >> weight >> fedToday;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(in, color);
    }
};

// ---------------------------- Bird ------------------------------------------
class Bird : public Animal {
private:
    bool canFly;      // умеет ли летать

public:
    Bird() : Animal(), canFly(false) {}

    Bird(const string& n, int a, double w, bool fly)
        : Animal(n, a, w), canFly(fly) {}

    void speak() const override { cout << name << ": Чирик-чирик!\n"; }
    string getType() const override {
        return canFly ? "Летающая птица" : "Нелетающая птица";
    }

    // Специфичный метод класса Bird
    void fly() const {
        if (canFly) cout << name << " взмахнула крыльями и полетела!\n";
        else        cout << name << " не умеет летать, но бодро бегает.\n";
    }

    void printInfo() const override {
        Animal::printInfo();
        cout << "Умеет летать: " << (canFly ? "да" : "нет") << "\n";
    }

    void saveToFile(ofstream& out) const override {
        out << "Bird\n" << name << "\n" << age << "\n" << weight << "\n"
            << fedToday << "\n" << canFly << "\n";
    }

    // bool читается потоком как 0/1 (без boolalpha).
    void loadFromFile(ifstream& in) override {
        getline(in, name);
        in >> age >> weight >> fedToday >> canFly;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
    }
};

// ============================================================================
// БЛОК 4. КЛАСС Zoo — контейнер и операции над животными
// ----------------------------------------------------------------------------
// vector<unique_ptr<Animal>> — полиморфное владение: в одном векторе
// хранятся объекты разных производных типов; при разрушении вектора
// вызываются виртуальные деструкторы (утечек нет).
// ============================================================================

class Zoo {
private:
    // Контейнер STL (требование ЛР17) + умные указатели (полиморфизм).
    vector<unique_ptr<Animal>> animals;

public:
    // ---------------------- Добавление --------------------------------------
    // Принимает уже созданный объект (фабрика — в main), проверяет на nullptr,
    // перемещает владение в вектор (move).
    void addAnimal(unique_ptr<Animal> a) {
        if (!a) throw InvalidInputException("пустой указатель на животное");
        animals.push_back(move(a));
        cout << "Животное добавлено. Всего в зоопарке: " << animals.size() << "\n";
    }

    // ---------------------- Удаление ----------------------------------------
    // removeByIndex закрывает требования «удалить несуществующий элемент»
    // (out_of_range) и «доступ к пустой коллекции» (EmptyCollectionException).
    void removeByIndex(int index) {
        if (animals.empty()) throw EmptyCollectionException();
        if (index < 0 || index >= static_cast<int>(animals.size()))
            throw out_of_range("Индекс " + to_string(index) +
                " вне диапазона (0-" +
                to_string(animals.size() - 1) + ")");
        animals.erase(animals.begin() + index);
        cout << "Животное по индексу " << index << " удалено.\n";
    }

    // removeByName демонстрирует find_if с лямбдой-предикатом.
    void removeByName(const string& name) {
        auto it = find_if(animals.begin(), animals.end(),
            [&name](const unique_ptr<Animal>& a) { return a->getName() == name; });
        if (it == animals.end())
            throw out_of_range("Животное с именем \"" + name + "\" не найдено");
        animals.erase(it);
        cout << "Животное \"" << name << "\" удалено.\n";
    }

    // ---------------------- Просмотр ----------------------------------------
    // showAll — полиморфный вывод: a->printInfo() вызывает реализацию
    // производного класса. const, потому что только читает.
    void showAll() const {
        if (animals.empty()) throw EmptyCollectionException();
        cout << "\n--- Все животные (" << animals.size() << ") ---\n";
        for (const auto& a : animals) {
            a->printInfo();
            cout << "-------------------------\n";
        }
    }

    // ---------------------- Кормление ---------------------------------------
    // feedAll не const, потому что feed() меняет fedToday.
    void feedAll() {
        if (animals.empty()) throw EmptyCollectionException();
        cout << "\n--- Кормление всех животных ---\n";
        for (auto& a : animals) a->feed();
    }

    void feedByName(const string& name) {
        auto it = find_if(animals.begin(), animals.end(),
            [&name](const unique_ptr<Animal>& a) { return a->getName() == name; });
        if (it == animals.end())
            throw out_of_range("Животное с именем \"" + name + "\" не найдено");
        (*it)->feed();
    }

    // ---------------------- Сортировка --------------------------------------
    // Требование «сортировка коллекции по заданному критерию».
    // Компаратор — лямбда, сравнивающая поля через геттеры (полиморфно).
    // sort требует random-access итераторов — vector подходит.
    void sortByAge() {
        sort(animals.begin(), animals.end(),
            [](const unique_ptr<Animal>& a, const unique_ptr<Animal>& b) {
                return a->getAge() < b->getAge();
            });
        cout << "Отсортировано по возрасту.\n";
    }

    void sortByWeight() {
        sort(animals.begin(), animals.end(),
            [](const unique_ptr<Animal>& a, const unique_ptr<Animal>& b) {
                return a->getWeight() < b->getWeight();
            });
        cout << "Отсортировано по весу.\n";
    }

    void sortByName() {
        sort(animals.begin(), animals.end(),
            [](const unique_ptr<Animal>& a, const unique_ptr<Animal>& b) {
                return a->getName() < b->getName();
            });
        cout << "Отсортировано по имени.\n";
    }

    // ---------------------- Поиск -------------------------------------------
    // Требование «поиск элементов по различным критериям».
    // findByName — точное совпадение (find_if).
    void findByName(const string& name) const {
        auto it = find_if(animals.begin(), animals.end(),
            [&name](const unique_ptr<Animal>& a) { return a->getName() == name; });
        if (it == animals.end()) {
            cout << "Животное \"" << name << "\" не найдено.\n";
            return;
        }
        (*it)->printInfo();
    }

    // findByType — подстрока в getType() (например, «птица» найдёт и
    // «Летающая птица», и «Нелетающая птица»). Регистрозависимо.
    void findByType(const string& type) const {
        bool found = false;
        for (const auto& a : animals) {
            if (a->getType().find(type) != string::npos) {
                a->printInfo();
                found = true;
            }
        }
        if (!found) cout << "Животных типа \"" << type << "\" не найдено.\n";
    }

    // findByAgeRange — перебор с условием.
    void findByAgeRange(int minAge, int maxAge) const {
        bool found = false;
        for (const auto& a : animals) {
            if (a->getAge() >= minAge && a->getAge() <= maxAge) {
                a->printInfo();
                found = true;
            }
        }
        if (!found) cout << "Животных в возрасте " << minAge
            << "-" << maxAge << " лет не найдено.\n";
    }

    // ---------------------- Сериализация ------------------------------------
    // Требование «сериализация в/из файла». Выбран текстовый формат.
    // saveToFile: сначала количество животных, затем для каждого — тип и поля
    // через виртуальный saveToFile (полиморфизм).
    void saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out.is_open()) throw FileOpenException(filename);   // ошибка открытия

        out << animals.size() << "\n";
        for (const auto& a : animals) a->saveToFile(out);

        if (!out.good()) throw ZooException("Ошибка записи в файл " + filename);
        cout << "Сохранено " << animals.size() << " животных в " << filename << "\n";
    }

    // loadFromFile: читает количество, затем в цикле — тип, создаёт «пустой»
    // объект нужного класса через make_unique, вызывает loadFromFile для чтения
    // полей, перемещает в вектор. animals.clear() — чтобы не смешивать данные.
    void loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in.is_open()) throw FileOpenException(filename);    // ошибка открытия

        size_t count = 0;
        in >> count;
        in.ignore(numeric_limits<streamsize>::max(), '\n');

        animals.clear();
        for (size_t i = 0; i < count; i++) {
            string type;
            getline(in, type);
            unique_ptr<Animal> a;
            if (type == "Dog")  a = make_unique<Dog>();
            else if (type == "Cat")  a = make_unique<Cat>();
            else if (type == "Bird") a = make_unique<Bird>();
            else throw ZooException("Неизвестный тип животного: " + type);

            a->loadFromFile(in);
            animals.push_back(move(a));
        }
        cout << "Загружено " << animals.size() << " животных из " << filename << "\n";
    }

    // ---------------------- Служебные ---------------------------------------
    size_t getSize() const { return animals.size(); }
    bool isEmpty() const { return animals.empty(); }
    void clear() { animals.clear(); cout << "Коллекция очищена.\n"; }
};

// ============================================================================
// БЛОК 5. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ВВОДА
// ----------------------------------------------------------------------------
// Централизованная обработка некорректного ввода — закрывает требование
// «некорректный ввод данных (не число)» (invalid_argument).
// При ошибке cin сбрасывается (clear), поток очищается до конца строки
// (ignore), бросается InvalidInputException.
// После readInt/readDouble вызывается ignore, чтобы «съесть» остаток строки
// перед следующим getline — иначе getline прочитает пустую строку.
// ============================================================================

int readInt(const string& prompt) {
    int value;
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw InvalidInputException("ожидалось целое число");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

double readDouble(const string& prompt) {
    double value;
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw InvalidInputException("ожидалось число");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

// readLine бросает исключение на пустую строку — защита от случайного Enter.
string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    if (s.empty()) throw InvalidInputException("строка не может быть пустой");
    return s;
}

void printMenu() {
    cout << "\n========== ЗООПАРК ==========\n"
        << "1.  Добавить собаку\n"
        << "2.  Добавить кошку\n"
        << "3.  Добавить птицу\n"
        << "4.  Показать всех животных\n"
        << "5.  Покормить всех\n"
        << "6.  Покормить по имени\n"
        << "7.  Удалить по индексу\n"
        << "8.  Удалить по имени\n"
        << "9.  Сортировать по возрасту\n"
        << "10. Сортировать по весу\n"
        << "11. Сортировать по имени\n"
        << "12. Найти по имени\n"
        << "13. Найти по типу\n"
        << "14. Найти по диапазону возраста\n"
        << "15. Сохранить в файл\n"
        << "16. Загрузить из файла\n"
        << "0.  Выход\n"
        << "Выберите действие: ";
}

int main() {
    setlocale(LC_ALL, "ru");   // корректный вывод кириллицы в консоли
    Zoo zoo;

    int choice = -1;
    while (choice != 0) {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cerr << "Ошибка: введите число.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        try {
            switch (choice) {
            case 1: {   // Добавить собаку
                string n = readLine("Имя: ");
                int a = readInt("Возраст: ");
                double w = readDouble("Вес: ");
                string b = readLine("Порода: ");
                zoo.addAnimal(make_unique<Dog>(n, a, w, b));
                break;
            }
            case 2: {   // Добавить кошку
                string n = readLine("Имя: ");
                int a = readInt("Возраст: ");
                double w = readDouble("Вес: ");
                string c = readLine("Окрас: ");
                zoo.addAnimal(make_unique<Cat>(n, a, w, c));
                break;
            }
            case 3: {   // Добавить птицу
                string n = readLine("Имя: ");
                int a = readInt("Возраст: ");
                double w = readDouble("Вес: ");
                int f = readInt("Умеет летать (1 - да, 0 - нет): ");
                zoo.addAnimal(make_unique<Bird>(n, a, w, f != 0));
                break;
            }
            case 4: zoo.showAll(); break;
            case 5: zoo.feedAll(); break;
            case 6: {   // Покормить по имени
                string n = readLine("Имя животного: ");
                zoo.feedByName(n);
                break;
            }
            case 7: {   // Удалить по индексу
                int idx = readInt("Индекс для удаления: ");
                zoo.removeByIndex(idx);
                break;
            }
            case 8: {   // Удалить по имени
                string n = readLine("Имя для удаления: ");
                zoo.removeByName(n);
                break;
            }
            case 9:  zoo.sortByAge(); break;
            case 10: zoo.sortByWeight(); break;
            case 11: zoo.sortByName(); break;
            case 12: {  // Найти по имени
                string n = readLine("Имя для поиска: ");
                zoo.findByName(n);
                break;
            }
            case 13: {  // Найти по типу
                string t = readLine("Тип (Собака/Кошка/птица): ");
                zoo.findByType(t);
                break;
            }
            case 14: {  // Найти по диапазону возраста
                int lo = readInt("Мин. возраст: ");
                int hi = readInt("Макс. возраст: ");
                zoo.findByAgeRange(lo, hi);
                break;
            }
            case 15: {  // Сохранить в файл
                string f = readLine("Имя файла: ");
                zoo.saveToFile(f);
                break;
            }
            case 16: {  // Загрузить из файла
                string f = readLine("Имя файла: ");
                zoo.loadFromFile(f);
                break;
            }
            case 0:
                cout << "Выход из программы.\n";
                break;
            default:
                cout << "Неизвестное действие.\n";
            }
        }
        // Порядок catch — от частного к общему.
        catch (const FileOpenException& e) {
            cerr << "Ошибка файла: " << e.what() << "\n";
        }
        catch (const InvalidInputException& e) {
            cerr << "Ошибка ввода: " << e.what() << "\n";
        }
        catch (const EmptyCollectionException& e) {
            cerr << "Ошибка: " << e.what() << "\n";
        }
        catch (const out_of_range& e) {
            cerr << "Ошибка диапазона: " << e.what() << "\n";
        }
        catch (const ZooException& e) {
            cerr << "Ошибка зоопарка: " << e.what() << "\n";
        }
        catch (const exception& e) {
            cerr << "Общая ошибка: " << e.what() << "\n";
        }
    }
    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
