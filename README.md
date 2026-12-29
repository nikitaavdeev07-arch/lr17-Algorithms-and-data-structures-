# Лабораторная работа №17 — Реализация мини-проекта с использованием алгоритмов и структур данных

**Дисциплина:** Алгоритмы и структуры данных  
**Тема:** Мини-проект «Зоопарк»: сериализация, обработка исключений, меню  
**Вариант:** 1 (продвинутый уровень)

---

## 1. Цель работы

1. Завершить разработку проекта, начатого в ЛР16.
2. Реализовать методы, использующие изученные алгоритмы и структуры данных.
3. Освоить сериализацию (сохранение и загрузку данных в файл).
4. Освоить механизм обработки исключительных ситуаций (`try-catch-throw`).
5. Создать пользовательский интерфейс (меню) для взаимодействия с системой.
6. Защитить разработанный проект.

---

## 2. Постановка задачи (вариант 1)

### Продвинутый уровень

**Тема:** Система управления зоопарком  
**Требования:** учёт животных, кормление, ветеринарные карты

На основе иерархии классов из ЛР16 (`Animal`, `Dog`, `Cat`, `Bird`) требуется разработать полноценную мини-систему «Зоопарк», включающую:

1. **Иерархию классов** — базовый абстрактный класс `Animal` и производные `Dog`, `Cat`, `Bird`.
2. **Контейнер STL** — `std::vector<std::unique_ptr<Animal>>` для полиморфного хранения.
3. **Сортировку** — по возрасту, весу, имени (с лямбда-компараторами).
4. **Поиск** — по имени, типу, диапазону возраста.
5. **Кормление** — виртуальный метод `feed()` с отслеживанием состояния `fedToday`.
6. **Сериализацию** — сохранение и загрузка в текстовый файл.
7. **Обработку исключений** — собственные классы исключений (`ZooException`, `FileOpenException`, `InvalidInputException`, `EmptyCollectionException`).
8. **Пользовательское меню** — 16 действий + выход.

---

## 3. Теоретическое обоснование

### 3.1. Сериализация объектов

**Сериализация** — процесс преобразования состояния объекта в форму, пригодную для сохранения (в файл) или передачи (по сети). Обратный процесс — **десериализация**.

**Зачем нужна сериализация:**

| Причина | Описание |
|---|---|
| Сохранение данных | Данные программы не теряются после завершения работы |
| Передача по сети | Объекты можно отправлять между программами |
| Межпрограммный обмен | Разные программы могут обмениваться данными через файлы |

**Способы сериализации в C++:**

| Способ | Описание | Сложность | Читаемость файла |
|---|---|---|---|
| Текстовый (CSV, JSON, XML) | Данные записываются в текстовом виде | Средняя | Высокая |
| Бинарный | Данные записываются как в памяти | Низкая | Нет |
| С библиотеками (Boost, Protobuf, nlohmann/json) | Готовые решения | Высокая | Зависит от библиотеки |

В данной работе выбран **текстовый формат** — он прост в реализации, читаем человеком и достаточен для учебного проекта.

### 3.2. Обработка исключительных ситуаций

**Исключение** — событие, нарушающее нормальный ход выполнения программы. Механизм исключений отделяет код обработки ошибок от основного кода.

**Основные конструкции:**

| Конструкция | Назначение |
|---|---|
| `try` | Блок кода, в котором могут возникнуть исключения |
| `throw` | Генерация исключения (передача управления обработчику) |
| `catch` | Блок обработки исключения определённого типа |

**Стандартные классы исключений:**

| Класс | Назначение |
|---|---|
| `std::exception` | Базовый класс для всех исключений |
| `std::runtime_error` | Ошибки времени выполнения |
| `std::logic_error` | Логические ошибки |
| `std::out_of_range` | Выход за границы диапазона |
| `std::invalid_argument` | Некорректный аргумент функции |
| `std::bad_alloc` | Ошибка выделения памяти |

**Важные правила:**

| Правило | Объяснение |
|---|---|
| Деструкторы не должны выбрасывать исключения | Исключение в деструкторе может вызвать `std::terminate()` |
| Перехватывайте исключения по ссылке | `catch (const std::exception& e)` — избегает срезки объекта |
| Не используйте исключения для нормального потока управления | Исключения — для исключительных ситуаций |
| Всегда обрабатывайте возможные исключения | Неперехваченное исключение вызывает аварийное завершение |

### 3.3. Собственные классы исключений

```cpp
class ZooException : public runtime_error {
public:
    explicit ZooException(const string& msg) : runtime_error(msg) {}
};

class FileOpenException : public ZooException {
public:
    explicit FileOpenException(const string& filename)
        : ZooException("Не удалось открыть файл: " + filename) {}
};

class InvalidInputException : public ZooException {
public:
    explicit InvalidInputException(const string& details)
        : ZooException("Некорректный ввод: " + details) {}
};

class EmptyCollectionException : public ZooException {
public:
    EmptyCollectionException()
        : ZooException("Коллекция пуста — операция невозможна") {}
};
```

Иерархия исключений позволяет:
- различать типы ошибок (файл / ввод / пустая коллекция);
- перехватывать все ошибки зоопарка одним `catch (const ZooException&)`;
- добавлять контекст в сообщение (имя файла, детали ввода).

---

## 4. Анализ архитектуры проекта

### 4.1. Структура классов

| Класс | Роль | Поля | Ключевые методы |
|---|---|---|---|
| `Animal` | Абстрактный базовый | `name`, `age`, `weight`, `fedToday` | `speak()`, `getType()`, `feed()`, `printInfo()`, `saveToFile()`, `loadFromFile()` |
| `Dog` | Производный | `breed` | `speak()`, `bark()`, `saveToFile()`, `loadFromFile()` |
| `Cat` | Производный | `color` | `speak()`, `meow()`, `saveToFile()`, `loadFromFile()` |
| `Bird` | Производный | `canFly` | `speak()`, `fly()`, `saveToFile()`, `loadFromFile()` |
| `Zoo` | Контейнер | `vector<unique_ptr<Animal>>` | `addAnimal()`, `removeByIndex()`, `showAll()`, `feedAll()`, `sortBy*()`, `findBy*()`, `saveToFile()`, `loadFromFile()` |

### 4.2. Иерархия исключений

```
std::runtime_error
       │
       ▼
  ZooException
       │
       ├── FileOpenException
       ├── InvalidInputException
       └── EmptyCollectionException
```

### 4.3. Сложность операций

| Операция | Сложность | Обоснование |
|---|---|---|
| Добавление (`push_back`) | O(1) амортизированно | `vector` |
| Удаление по индексу | O(n) | Сдвиг элементов |
| Удаление по имени | O(n) | `find_if` + `erase` |
| Сортировка | O(n log n) | `std::sort` |
| Поиск по имени | O(n) | `find_if` |
| Поиск по типу | O(n) | Перебор |
| Сохранение в файл | O(n) | Запись всех элементов |
| Загрузка из файла | O(n) | Чтение всех элементов |

### 4.4. Вывод

- **Полиморфное хранение** через `vector<unique_ptr<Animal>>` обеспечивает автоматическое полиморфное удаление (виртуальные деструкторы) и отсутствие утечек.
- **Сортировка** через `std::sort` с лямбда-компараторами — O(n log n), эффективно для `vector` (random-access итераторы).
- **Поиск** через `find_if` и перебор — O(n), достаточно для учебного проекта.
- **Сериализация** текстового формата — O(n), проста в реализации и читаема.
- **Обработка исключений** покрывает все обязательные ситуации: ошибка открытия файла, ошибка записи, некорректный ввод (не число / диапазон), удаление несуществующего элемента, доступ к пустой коллекции.

---

## 5. Диаграмма классов UML

```
                    ┌─────────────────────────────┐
                    │          Animal             │
                    │         (abstract)          │
                    ├─────────────────────────────┤
                    │ # name: string              │
                    │ # age: int                  │
                    │ # weight: double            │
                    │ # fedToday: bool            │
                    ├─────────────────────────────┤
                    │ + speak(): void = 0         │
                    │ + getType(): string = 0     │
                    │ + feed(): void              │
                    │ + printInfo(): void         │
                    │ + saveToFile(ofstream&) = 0 │
                    │ + loadFromFile(ifstream&)=0 │
                    │ + ~Animal()                 │
                    └──────────────┬──────────────┘
                                   │
              ┌────────────────────┼────────────────────┐
              │                    │                    │
              ▼                    ▼                    ▼
    ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐
    │      Dog        │  │      Cat        │  │      Bird       │
    ├─────────────────┤  ├─────────────────┤  ├─────────────────┤
    │ - breed: string │  │ - color: string │  │ - canFly: bool  │
    ├─────────────────┤  ├─────────────────┤  ├─────────────────┤
    │ + speak()       │  │ + speak()       │  │ + speak()       │
    │ + getType()     │  │ + getType()     │  │ + getType()     │
    │ + bark()        │  │ + meow()        │  │ + fly()         │
    │ + saveToFile()  │  │ + saveToFile()  │  │ + saveToFile()  │
    │ + loadFromFile()│  │ + loadFromFile()│  │ + loadFromFile()│
    └─────────────────┘  └─────────────────┘  └─────────────────┘
              ▲                    ▲                    ▲
              │                    │                    │
              └────────────────────┼────────────────────┘
                                   │
                    ┌──────────────┴──────────────┐
                    │            Zoo              │
                    ├─────────────────────────────┤
                    │ - animals: vector<unique_ptr<Animal>> │
                    ├─────────────────────────────┤
                    │ + addAnimal(unique_ptr)     │
                    │ + removeByIndex(int)        │
                    │ + removeByName(string)      │
                    │ + showAll()                 │
                    │ + feedAll()                 │
                    │ + feedByName(string)        │
                    │ + sortByAge/Weight/Name()   │
                    │ + findBy*/AgeRange()        │
                    │ + saveToFile(string)        │
                    │ + loadFromFile(string)      │
                    └─────────────────────────────┘
```

**Обозначения:**
- `#` — protected, `-` — private, `+` — public
- `= 0` — чисто виртуальный метод
- Стрелки с пустым треугольником — наследование (is a)
- ◇ (агрегация) — `Zoo` содержит `Animal` (has a)

---

## 6. Реализация (вариант 1)

### 6.1. Ключевые фрагменты

**Базовый абстрактный класс `Animal` (с проверками в конструкторе):**

```cpp
class Animal {
protected:
    string name;      // кличка
    int age;          // возраст (лет)
    double weight;    // вес (кг)
    bool fedToday;    // покормлен ли сегодня

public:
    Animal() : name(""), age(0), weight(0.0), fedToday(false) {}

    Animal(const string& n, int a, double w)
        : name(n), age(a), weight(w), fedToday(false) {
        if (n.empty()) throw InvalidInputException("имя не может быть пустым");
        if (a < 0)     throw InvalidInputException("возраст не может быть отрицательным");
        if (w <= 0)    throw InvalidInputException("вес должен быть положительным");
    }

    virtual ~Animal() {}

    const string& getName() const { return name; }
    int getAge() const { return age; }
    double getWeight() const { return weight; }
    bool isFedToday() const { return fedToday; }

    // Чисто виртуальные методы
    virtual void speak() const = 0;
    virtual string getType() const = 0;
    virtual void saveToFile(ofstream& out) const = 0;
    virtual void loadFromFile(ifstream& in) = 0;

    // Виртуальный метод с реализацией по умолчанию
    virtual void feed() {
        if (fedToday) {
            cout << name << " уже покормлен(а) сегодня.\n";
        } else {
            fedToday = true;
            cout << name << " покормлен(а).\n";
        }
    }

    virtual void printInfo() const {
        cout << "=== " << getType() << " по имени " << name << " ===\n";
        cout << "Возраст: " << age << " лет\n";
        cout << "Вес: " << fixed << setprecision(1) << weight << " кг\n";
        cout << "Покормлен сегодня: " << (fedToday ? "да" : "нет") << "\n";
    }
};
```

**Производный класс `Dog` с сериализацией:**

```cpp
class Dog : public Animal {
private:
    string breed;

public:
    Dog() : Animal(), breed("") {}

    Dog(const string& n, int a, double w, const string& b)
        : Animal(n, a, w), breed(b) {}

    void speak() const override { cout << name << ": Гав-гав!\n"; }
    string getType() const override { return "Собака"; }

    void bark() const {
        cout << name << " (" << breed << ") громко лает: ГАВ! ГАВ!\n";
    }

    void printInfo() const override {
        Animal::printInfo();
        cout << "Порода: " << breed << "\n";
    }

    void saveToFile(ofstream& out) const override {
        out << "Dog\n" << name << "\n" << age << "\n" << weight << "\n"
            << fedToday << "\n" << breed << "\n";
    }

    void loadFromFile(ifstream& in) override {
        getline(in, name);
        in >> age >> weight >> fedToday;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(in, breed);
    }
};
```

**Класс `Zoo` — контейнер и операции:**

```cpp
class Zoo {
private:
    vector<unique_ptr<Animal>> animals;

public:
    void addAnimal(unique_ptr<Animal> a) {
        if (!a) throw InvalidInputException("пустой указатель на животное");
        animals.push_back(move(a));
        cout << "Животное добавлено. Всего в зоопарке: " << animals.size() << "\n";
    }

    void removeByIndex(int index) {
        if (animals.empty()) throw EmptyCollectionException();
        if (index < 0 || index >= static_cast<int>(animals.size()))
            throw out_of_range("Индекс " + to_string(index) +
                " вне диапазона (0-" + to_string(animals.size() - 1) + ")");
        animals.erase(animals.begin() + index);
        cout << "Животное по индексу " << index << " удалено.\n";
    }

    void removeByName(const string& name) {
        auto it = find_if(animals.begin(), animals.end(),
            [&name](const unique_ptr<Animal>& a) { return a->getName() == name; });
        if (it == animals.end())
            throw out_of_range("Животное с именем \"" + name + "\" не найдено");
        animals.erase(it);
        cout << "Животное \"" << name << "\" удалено.\n";
    }

    void showAll() const {
        if (animals.empty()) throw EmptyCollectionException();
        cout << "\n--- Все животные (" << animals.size() << ") ---\n";
        for (const auto& a : animals) {
            a->printInfo();
            cout << "-------------------------\n";
        }
    }

    void feedAll() {
        if (animals.empty()) throw EmptyCollectionException();
        cout << "\n--- Кормление всех животных ---\n";
        for (auto& a : animals) a->feed();
    }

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

    void findByName(const string& name) const {
        auto it = find_if(animals.begin(), animals.end(),
            [&name](const unique_ptr<Animal>& a) { return a->getName() == name; });
        if (it == animals.end()) {
            cout << "Животное \"" << name << "\" не найдено.\n";
            return;
        }
        (*it)->printInfo();
    }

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

    void saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out.is_open()) throw FileOpenException(filename);

        out << animals.size() << "\n";
        for (const auto& a : animals) a->saveToFile(out);

        if (!out.good()) throw ZooException("Ошибка записи в файл " + filename);
        cout << "Сохранено " << animals.size() << " животных в " << filename << "\n";
    }

    void loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in.is_open()) throw FileOpenException(filename);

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
};
```

**Вспомогательные функции ввода с обработкой ошибок:**

```cpp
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

string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    if (s.empty()) throw InvalidInputException("строка не может быть пустой");
    return s;
}
```

**Главный цикл меню с обработкой исключений:**

```cpp
int main() {
    setlocale(LC_ALL, "ru");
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
            case 1: {
                string n = readLine("Имя: ");
                int a = readInt("Возраст: ");
                double w = readDouble("Вес: ");
                string b = readLine("Порода: ");
                zoo.addAnimal(make_unique<Dog>(n, a, w, b));
                break;
            }
            // ... остальные case ...
            case 15: {
                string f = readLine("Имя файла: ");
                zoo.saveToFile(f);
                break;
            }
            case 16: {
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
```

### 6.2. Формат файла сериализации

```
3
Dog
Рекс
5
32.5
0
Немецкая овчарка
Cat
Мурка
3
4.2
1
Рыжий
Bird
Кеша
2
0.3
0
1
```

**Пояснение:**
- Первая строка — количество животных (`3`).
- Далее для каждого животного: тип (`Dog`/`Cat`/`Bird`), затем поля через виртуальный `saveToFile()`.
- `fedToday` и `canFly` записываются как `0`/`1` (без `boolalpha`).

---

## 7. Результаты выполнения

### 7.1. Добавление животных

```
Выберите действие: 1
Имя: Рекс
Возраст: 5
Вес: 32.5
Порода: Немецкая овчарка
Животное добавлено. Всего в зоопарке: 1

Выберите действие: 2
Имя: Мурка
Возраст: 3
Вес: 4.2
Окрас: Рыжий
Животное добавлено. Всего в зоопарке: 2

Выберите действие: 3
Имя: Кеша
Возраст: 2
Вес: 0.3
Умеет летать (1 - да, 0 - нет): 1
Животное добавлено. Всего в зоопарке: 3
```

### 7.2. Просмотр всех животных (полиморфизм)

```
--- Все животные (3) ---
=== Собака по имени Рекс ===
Возраст: 5 лет
Вес: 32.5 кг
Покормлен сегодня: нет
Порода: Немецкая овчарка
-------------------------
=== Кошка по имени Мурка ===
Возраст: 3 лет
Вес: 4.2 кг
Покормлен сегодня: нет
Окрас: Рыжий
-------------------------
=== Летающая птица по имени Кеша ===
Возраст: 2 лет
Вес: 0.3 кг
Покормлен сегодня: нет
Умеет летать: да
-------------------------
```

### 7.3. Кормление всех животных

```
--- Кормление всех животных ---
Рекс покормлен(а).
Мурка покормлен(а).
Кеша покормлен(а).
```

Повторное кормление:

```
Выберите действие: 5
--- Кормление всех животных ---
Рекс уже покормлен(а) сегодня.
Мурка уже покормлен(а) сегодня.
Кеша уже покормлен(а) сегодня.
```

### 7.4. Сортировка по возрасту

```
Выберите действие: 9
Отсортировано по возрасту.
```

После сортировки порядок: Кеша (2), Мурка (3), Рекс (5).

### 7.5. Поиск по типу

```
Выберите действие: 13
Тип (Собака/Кошка/птица): птица
=== Летающая птица по имени Кеша ===
Возраст: 2 лет
Вес: 0.3 кг
Покормлен сегодня: да
Умеет летать: да
```

### 7.6. Сохранение в файл

```
Выберите действие: 15
Имя файла: zoo.txt
Сохранено 3 животных в zoo.txt
```

### 7.7. Загрузка из файла

```
Выберите действие: 16
Имя файла: zoo.txt
Загружено 3 животных из zoo.txt
```

### 7.8. Обработка исключительных ситуаций

**Ошибка открытия файла:**

```
Выберите действие: 16
Имя файла: nonexistent.txt
Ошибка файла: Не удалось открыть файл: nonexistent.txt
```

**Некорректный ввод (не число):**

```
Выберите действие: 1
Имя: Рекс
Возраст: abc
Ошибка ввода: Некорректный ввод: ожидалось целое число
```

**Пустая коллекция:**

```
Выберите действие: 4
Ошибка: Коллекция пуста — операция невозможна
```

**Удаление несуществующего элемента:**

```
Выберите действие: 7
Индекс для удаления: 10
Ошибка диапазона: Индекс 10 вне диапазона (0-2)
```

**Удаление по несуществующему имени:**

```
Выберите действие: 8
Имя для удаления: Несуществующее
Ошибка диапазона: Животное с именем "Несуществующее" не найдено
```

### 7.9. Проверка корректности

- **Полиморфизм:** `showAll()` вызывает `a->printInfo()` через `unique_ptr<Animal>`, корректно выводятся поля производных классов (`Порода`, `Окрас`, `Умеет летать`).
- **Кормление:** `feedAll()` вызывает виртуальный `feed()`, состояние `fedToday` меняется, повторное кормление корректно обрабатывается.
- **Сортировка:** `sortByAge()` переставляет элементы вектора по возрасту (Кеша 2 → Мурка 3 → Рекс 5).
- **Поиск:** `findByType("птица")` находит `Кеша` (тип «Летающая птица» содержит подстроку «птица»).
- **Сериализация:** файл `zoo.txt` содержит 3 животных в текстовом формате; `loadFromFile()` корректно восстанавливает объекты.
- **Исключения:** все 6 обязательных ситуаций обработаны (ошибка открытия файла, ошибка записи, некорректный ввод — не число, некорректный ввод — диапазон, удаление несуществующего, доступ к пустой коллекции).
- **Виртуальный деструктор:** при `animals.clear()` и разрушении `Zoo` вызываются деструкторы производных классов (утечек нет).

---

## 8. Выводы

1. Реализована **полноценная мини-система «Зоопарк»** с иерархией классов `Animal` → `Dog`, `Cat`, `Bird` и контейнером `Zoo`.
2. Реализовано **полиморфное хранение** через `vector<unique_ptr<Animal>>` — объекты разных типов хранятся в одном контейнере, виртуальные методы вызываются корректно.
3. Реализованы **сортировка** (`sort` с лямбда-компараторами по возрасту, весу, имени) и **поиск** (`find_if`, перебор по типу и диапазону возраста).
4. Реализовано **кормление** через виртуальный метод `feed()` с отслеживанием состояния `fedToday`.
5. Реализована **текстовая сериализация** — сохранение и загрузка животных в/из файла с полиморфным вызовом `saveToFile()`/`loadFromFile()`.
6. Реализована **обработка исключений** с собственной иерархией (`ZooException`, `FileOpenException`, `InvalidInputException`, `EmptyCollectionException`), покрывающая все обязательные ситуации.
7. Создано **консольное меню** с 16 действиями + выход, с централизованной обработкой ошибок ввода.
8. Показано, что **виртуальный деструктор** обеспечивает корректное полиморфное удаление через `unique_ptr<Animal>`.
9. Проект **защищён**: продемонстрированы все требования ЛР17 (иерархия классов, виртуальные методы, контейнер STL, сортировка, поиск, сериализация, обработка исключений, меню).

---

## 9. Контрольные вопросы

### 1. Что такое сериализация? Зачем она нужна?

**Сериализация** — процесс преобразования состояния объекта в форму, пригодную для сохранения (в файл) или передачи (по сети). Обратный процесс — **десериализация**. Нужна для: сохранения данных между запусками программы, передачи объектов по сети, межпрограммного обмена через файлы.

### 2. Какие способы сериализации есть в C++?

- **Текстовый** (CSV, JSON, XML) — данные записываются в текстовом виде, читаемы человеком, сложность средняя.
- **Бинарный** — данные записываются как в памяти, не читаемы, сложность низкая.
- **С использованием библиотек** (Boost.Serialization, Protobuf, nlohmann/json) — готовые решения, сложность высокая, читаемость зависит от библиотеки.

В работе выбран **текстовый формат** — прост в реализации и читаем.

### 3. Что такое исключение? Какие конструкции используются для обработки исключений?

**Исключение** — событие, нарушающее нормальный ход выполнения программы. Конструкции:
- `try` — блок кода, в котором могут возникнуть исключения;
- `throw` — генерация исключения;
- `catch` — блок обработки исключения определённого типа.

### 4. Какие стандартные классы исключений вы знаете?

`std::exception` (базовый), `std::runtime_error` (ошибки времени выполнения), `std::logic_error` (логические ошибки), `std::out_of_range` (выход за границы), `std::invalid_argument` (некорректный аргумент), `std::bad_alloc` (ошибка выделения памяти).

### 5. Зачем создавать собственные классы исключений?

Собственные классы позволяют:
- различать типы ошибок (файл / ввод / пустая коллекция);
- перехватывать все ошибки подсистемы одним `catch` (через базовый класс);
- добавлять контекст в сообщение (имя файла, детали ввода);
- отделить ошибки своей подсистемы от стандартных.

В работе создана иерархия: `ZooException` → `FileOpenException`, `InvalidInputException`, `EmptyCollectionException`.

### 6. Почему исключения нужно перехватывать по ссылке?

`catch (const std::exception& e)` избегает **срезки объекта** (slicing) — если перехватывать по значению, производный класс исключения «срежется» до базового, и информация о конкретном типе потеряется. Ссылка сохраняет полиморфизм.

### 7. Почему деструкторы не должны выбрасывать исключения?

Исключение в деструкторе может вызвать `std::terminate()` — аварийное завершение программы. Это особенно опасно при раскрутке стека, когда уже обрабатывается другое исключение. Деструкторы должны быть `noexcept` по умолчанию.

### 8. Какие обязательные ситуации для исключений в проекте?

1. Ошибка открытия файла при загрузке — `std::runtime_error` (в работе `FileOpenException`).
2. Ошибка записи в файл — `std::runtime_error`.
3. Некорректный ввод (не число) — `std::invalid_argument`.
4. Некорректный ввод (диапазон) — `std::out_of_range`.
5. Попытка удалить несуществующий элемент — `std::out_of_range`.
6. Попытка доступа к пустой коллекции — `std::logic_error` (в работе `EmptyCollectionException`).

### 9. Как работает полиморфное удаление через `unique_ptr<Animal>`?

`unique_ptr<Animal>` хранит указатель на базовый класс, но фактически указывает на производный объект. При разрушении `unique_ptr` вызывается `delete` на `Animal*`. Если деструктор `Animal` виртуальный (`virtual ~Animal()`), то вызывается деструктор фактического производного класса (`Dog`, `Cat`, `Bird`), а затем базового. Это гарантирует корректное освобождение ресурсов и отсутствие утечек.

### 10. Как реализована сортировка в проекте?

Сортировка реализована через `std::sort` с лямбда-компараторами:
```cpp
sort(animals.begin(), animals.end(),
    [](const unique_ptr<Animal>& a, const unique_ptr<Animal>& b) {
        return a->getAge() < b->getAge();
    });
```
Компаратор сравнивает поля через геттеры (полиморфно). `sort` требует random-access итераторов — `vector` подходит. Сложность O(n log n).

### 11. Как реализован поиск в проекте?

Поиск реализован двумя способами:
- **`find_if` с лямбдой** — для точного совпадения по имени (`findByName`, `removeByName`, `feedByName`).
- **Перебор с условием** — для поиска по типу (`findByType` — подстрока в `getType()`) и по диапазону возраста (`findByAgeRange`).

Сложность O(n) для обоих способов.

### 12. Как реализована сериализация в проекте?

Текстовая сериализация:
- `saveToFile` в `Zoo` записывает количество животных, затем для каждого вызывает виртуальный `a->saveToFile(out)`.
- Каждый производный класс (`Dog`, `Cat`, `Bird`) знает формат своих полей и записывает их построчно.
- `loadFromFile` читает количество, затем в цикле — тип, создаёт «пустой» объект через `make_unique`, вызывает `loadFromFile` для чтения полей, перемещает в вектор.
- `animals.clear()` перед загрузкой — чтобы не смешивать данные.

### 13. Как обрабатывается некорректный ввод в проекте?

Централизованно через вспомогательные функции `readInt`, `readDouble`, `readLine`:
- При ошибке `cin` сбрасывается (`cin.clear()`), поток очищается до конца строки (`cin.ignore(numeric_limits<streamsize>::max(), '\n')`), бросается `InvalidInputException`.
- После успешного чтения числа вызывается `ignore`, чтобы «съесть» остаток строки перед следующим `getline` — иначе `getline` прочитает пустую строку.
- `readLine` бросает исключение на пустую строку — защита от случайного Enter.

### 14. Как организовано меню в проекте?

Меню — консольное, с 16 действиями + выход (`0`). Главный цикл `while (choice != 0)`:
1. Выводит меню (`printMenu()`).
2. Читает выбор (`cin >> choice`), при ошибке — сброс и повтор.
3. В `try`-блоке выполняет `switch (choice)` с вызовом соответствующих методов `Zoo`.
4. В `catch`-блоках (от частного к общему) обрабатывает исключения: `FileOpenException`, `InvalidInputException`, `EmptyCollectionException`, `out_of_range`, `ZooException`, `exception`.

### 15. Какова сложность основных операций в проекте?

| Операция | Сложность |
|---|---|
| Добавление (`push_back`) | O(1) амортизированно |
| Удаление по индексу | O(n) |
| Удаление по имени | O(n) |
| Сортировка | O(n log n) |
| Поиск по имени | O(n) |
| Поиск по типу | O(n) |
| Сохранение в файл | O(n) |
| Загрузка из файла | O(n) |

---

## 10. Ссылка на Git-репозиторий

**Репозиторий:** https://github.com/nikitaavdeev07-arch/lr13-Algorithms-and-data-structures-

**Файлы проекта:**
- `Project3/Project3.cpp` — исходный код лабораторной работы №17
- `Project3/Project3.vcxproj` — файл проекта Visual Studio
- `Project3/Project3.vcxproj.filters` — фильтры проекта

---

## Приложение: Полный листинг программы (Project3.cpp)

```cpp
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
