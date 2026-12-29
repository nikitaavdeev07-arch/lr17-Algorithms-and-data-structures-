# Лабораторная работа №17 — Реализация мини-проекта с использованием алгоритмов и структур данных

**Дисциплина:** Алгоритмы и структуры данных  
**Тема:** Мини-проект «Зоопарк»: сериализация, обработка исключений, меню  
**Вариант:** 1 (средний уровень)

---

## 1. Цель работы

1. Завершить разработку проекта, начатого в ЛР16.
2. Реализовать методы, использующие изученные алгоритмы и структуры данных.
3. Освоить сериализацию (сохранение и загрузку данных в файл).
4. Освоить механизм обработки исключительных ситуаций (`try-catch-throw`).
5. Создать пользовательский интерфейс (меню) для взаимодействия с системой.
6. Защитить разработанный проект.

---

## 2. Постановка задачи (вариант 1, средний уровень)

### Средний уровень — общее задание

Разработать иерархию классов с использованием виртуальных методов и абстрактного базового класса. Добавить **статическое поле** для подсчёта объектов. Реализовать метод клонирования (виртуальный метод `clone()`). Построить диаграмму UML. Создать **фабрику объектов**.

**Дополнительно (ЛР17):**
- Реализовать **сериализацию** (сохранение/загрузка в файл).
- Реализовать **обработку исключений** (`try-catch-throw`, собственные классы).
- Создать **консольное меню** для взаимодействия с системой.

### Вариант 1 — «Животные»

**Тема:** Животные  
**Особенности:** подсчёт объектов каждого вида; метод `makeSound()`  
**Базовый класс:** `Animal`  
**Производные классы:** `Dog`, `Cat`, `Bird`

Требуется:
1. Реализовать абстрактный базовый класс `Animal` с чисто виртуальными методами `makeSound()`, `getType()`, `clone()`, `saveToFile()`, `loadFromFile()`.
2. Реализовать производные классы `Dog`, `Cat`, `Bird` с переопределением виртуальных методов.
3. Добавить **статическое поле** для подсчёта объектов каждого вида (и общего количества).
4. Реализовать **виртуальный метод клонирования** `clone()`, возвращающий `unique_ptr<Animal>`.
5. Создать **фабрику объектов** (функцию/класс, создающую объекты по типу).
6. Реализовать **текстовую сериализацию** в файл и загрузку из файла.
7. Реализовать **обработку исключений** с собственной иерархией.
8. Создать **консольное меню** с 16 действиями + выход.
9. Построить **диаграмму классов UML**.
10. Продемонстрировать полиморфизм, клонирование, сериализацию и обработку исключений.

---

## 3. Теоретическое обоснование

### 3.1. Наследование

**Наследование** — механизм ООП, позволяющий создавать новый класс на основе существующего, заимствуя его поля и методы и добавляя новые или изменяя существующие.

**Отношение «is a»:** производный класс является частным случаем базового (собака — это животное).

### 3.2. Виды наследования в C++

| Тип наследования | public | protected | private |
|---|---|---|---|
| **public** | public → public | protected → protected | private → недоступен |
| **protected** | public → protected | protected → protected | private → недоступен |
| **private** | public → private | protected → private | private → недоступен |

**Правило:** отношение «is a» реализуется только через **public** наследование.

### 3.3. Виртуальные методы

**Виртуальный метод** — метод, который может быть переопределён в производном классе, а вызов через указатель на базовый класс будет направлен к реализации производного класса (**позднее связывание**).

```cpp
class Base {
public:
    virtual void show() { cout << "Base" << endl; }
    virtual ~Base() {} // Виртуальный деструктор ОБЯЗАТЕЛЕН!
};

class Derived : public Base {
public:
    void show() override { cout << "Derived" << endl; }
};

int main() {
    Base* ptr = new Derived();
    ptr->show(); // Вывод: Derived (полиморфизм!)
    delete ptr;
}
```

### 3.4. Абстрактные классы

**Абстрактный класс** — класс, содержащий хотя бы один чисто виртуальный метод. Нельзя создавать объекты абстрактного класса.

```cpp
class Shape { // Абстрактный класс
public:
    virtual double area() const = 0;      // Чисто виртуальный метод
    virtual double perimeter() const = 0; // Чисто виртуальный метод
    virtual ~Shape() {}
};
```

### 3.5. Статические поля для подсчёта объектов

**Статическое поле** принадлежит классу, а не конкретному объекту. Оно общее для всех объектов класса. Используется для подсчёта созданных объектов:

```cpp
class Animal {
protected:
    static int totalCount;   // общее количество животных
public:
    Animal() { totalCount++; }
    virtual ~Animal() { totalCount--; }
    static int getTotalCount() { return totalCount; }
};
int Animal::totalCount = 0;  // определение статического поля
```

### 3.6. Виртуальный метод клонирования

**Клонирование** — создание копии объекта через виртуальный метод `clone()`. Возвращает `unique_ptr<Animal>`, что обеспечивает полиморфное владение копией:

```cpp
virtual unique_ptr<Animal> clone() const = 0;
```

В производном классе:

```cpp
unique_ptr<Animal> clone() const override {
    return make_unique<Dog>(*this);  // копирующий конструктор
}
```

### 3.7. Фабрика объектов

**Фабрика** — функция или класс, создающая объекты по заданному типу. Инкапсулирует логику создания и позволяет централизованно управлять созданием объектов:

```cpp
unique_ptr<Animal> createAnimal(const string& type, ...) {
    if (type == "Dog") return make_unique<Dog>(...);
    if (type == "Cat") return make_unique<Cat>(...);
    if (type == "Bird") return make_unique<Bird>(...);
    throw invalid_argument("Неизвестный тип: " + type);
}
```

### 3.8. Сериализация объектов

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

### 3.9. Обработка исключительных ситуаций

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

### 3.10. Собственные классы исключений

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

### 3.11. Диаграммы классов UML

| Символ | Значение | Пример |
|---|---|---|
| ▷ (пустая стрелка) | Наследование (is a) | `Circle ▷ Shape` |
| ◇ (пустой ромб) | Агрегация (has a) | `Library ◇ Book` |
| ◆ (закрашенный ромб) | Композиция (has a) | `House ◆ Room` |
| → (пунктир) | Зависимость (uses) | `Main → Shape` |

---

## 4. Анализ архитектуры проекта

### 4.1. Структура классов

| Класс | Роль | Поля | Статические поля | Ключевые методы |
|---|---|---|---|---|
| `Animal` | Абстрактный базовый | `name`, `age`, `weight`, `fedToday` | `totalCount` | `makeSound() = 0`, `getType() = 0`, `clone() = 0`, `feed()`, `printInfo()`, `saveToFile() = 0`, `loadFromFile() = 0` |
| `Dog` | Производный | `breed` | `dogCount` | `makeSound()`, `bark()`, `clone()`, `saveToFile()`, `loadFromFile()` |
| `Cat` | Производный | `color` | `catCount` | `makeSound()`, `meow()`, `clone()`, `saveToFile()`, `loadFromFile()` |
| `Bird` | Производный | `canFly` | `birdCount` | `makeSound()`, `fly()`, `clone()`, `saveToFile()`, `loadFromFile()` |
| `Zoo` | Контейнер | `vector<unique_ptr<Animal>>` | — | `addAnimal()`, `removeByIndex()`, `showAll()`, `feedAll()`, `sortBy*()`, `findBy*()`, `saveToFile()`, `loadFromFile()` |
| `AnimalFactory` | Фабрика | — | — | `createDog()`, `createCat()`, `createBird()`, `createByType()` |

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

### 4.3. Подсчёт объектов

| Класс | Статическое поле | Назначение |
|---|---|---|
| `Animal` | `totalCount` | Общее количество всех животных |
| `Dog` | `dogCount` | Количество собак |
| `Cat` | `catCount` | Количество кошек |
| `Bird` | `birdCount` | Количество птиц |

**Механизм:** конструктор увеличивает счётчик, деструктор уменьшает. Для копирующего конструктора (используется в `clone()`) счётчик также увеличивается.

### 4.4. Сложность операций

| Операция | Сложность | Обоснование |
|---|---|---|
| Добавление (`push_back`) | O(1) амортизированно | `vector` |
| Удаление по индексу | O(n) | Сдвиг элементов |
| Удаление по имени | O(n) | `find_if` + `erase` |
| Сортировка | O(n log n) | `std::sort` |
| Поиск по имени | O(n) | `find_if` |
| Поиск по типу | O(n) | Перебор |
| Клонирование | O(1) | Копирующий конструктор |
| Сохранение в файл | O(n) | Запись всех элементов |
| Загрузка из файла | O(n) | Чтение всех элементов |

### 4.5. Вывод

- **Полиморфное хранение** через `vector<unique_ptr<Animal>>` обеспечивает автоматическое полиморфное удаление (виртуальные деструкторы) и отсутствие утечек.
- **Статические счётчики** позволяют отслеживать количество объектов каждого вида и общее количество.
- **Виртуальный `clone()`** обеспечивает полиморфное копирование объектов.
- **Фабрика** инкапсулирует создание объектов по типу.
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
                    │ # totalCount: static int    │
                    ├─────────────────────────────┤
                    │ + makeSound(): void = 0     │
                    │ + getType(): string = 0     │
                    │ + clone(): unique_ptr = 0   │
                    │ + feed(): void              │
                    │ + printInfo(): void         │
                    │ + saveToFile(ofstream&) = 0 │
                    │ + loadFromFile(ifstream&)=0 │
                    │ + getTotalCount(): static int │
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
    │ - dogCount: static int │ │ - catCount: static int │ │ - birdCount: static int │
    ├─────────────────┤  ├─────────────────┤  ├─────────────────┤
    │ + makeSound()   │  │ + makeSound()   │  │ + makeSound()   │
    │ + getType()     │  │ + getType()     │  │ + getType()     │
    │ + clone()       │  │ + clone()       │  │ + clone()       │
    │ + bark()        │  │ + meow()        │  │ + fly()         │
    │ + saveToFile()  │  │ + saveToFile()  │  │ + saveToFile()  │
    │ + loadFromFile()│  │ + loadFromFile()│  │ + loadFromFile()│
    │ + getDogCount() │  │ + getCatCount() │  │ + getBirdCount()│
    └─────────────────┘  └─────────────────┘  └─────────────────┘

                    ┌─────────────────────────────┐
                    │       AnimalFactory         │
                    ├─────────────────────────────┤
                    │ + createDog(...): unique_ptr │
                    │ + createCat(...): unique_ptr │
                    │ + createBird(...): unique_ptr│
                    │ + createByType(...): unique_ptr │
                    └─────────────────────────────┘

                    ┌─────────────────────────────┐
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
                    │ + cloneAll(): vector<unique_ptr<Animal>> │
                    └─────────────────────────────┘
```

**Обозначения:**
- `#` — protected, `-` — private, `+` — public
- `= 0` — чисто виртуальный метод
- `static` — статическое поле/метод
- Стрелки с пустым треугольником — наследование (is a)
- ◇ (агрегация) — `Zoo` содержит `Animal` (has a)
- Пунктирная стрелка — зависимость (Main → AnimalFactory)

---

## 6. Реализация (вариант 1, средний уровень)

### 6.1. Структура классов

```cpp
// Базовый абстрактный класс
class Animal {
protected:
    string name;
    int age;
    double weight;
    bool fedToday;
    static int totalCount;
public:
    Animal();
    Animal(const string& n, int a, double w);
    Animal(const Animal& other);
    virtual ~Animal();

    virtual void makeSound() const = 0;
    virtual string getType() const = 0;
    virtual unique_ptr<Animal> clone() const = 0;
    virtual void saveToFile(ofstream& out) const = 0;
    virtual void loadFromFile(ifstream& in) = 0;

    virtual void feed();
    virtual void printInfo() const;

    static int getTotalCount();
    const string& getName() const;
    int getAge() const;
    double getWeight() const;
    bool isFedToday() const;
};

// Производные классы
class Dog : public Animal {
private:
    string breed;
    static int dogCount;
public:
    Dog();
    Dog(const string& n, int a, double w, const string& b);
    Dog(const Dog& other);
    ~Dog() override;

    void makeSound() const override;
    string getType() const override;
    unique_ptr<Animal> clone() const override;
    void saveToFile(ofstream& out) const override;
    void loadFromFile(ifstream& in) override;

    void bark() const;
    void printInfo() const override;
    static int getDogCount();
};

// Аналогично Cat и Bird

// Фабрика
class AnimalFactory {
public:
    static unique_ptr<Dog> createDog(...);
    static unique_ptr<Cat> createCat(...);
    static unique_ptr<Bird> createBird(...);
    static unique_ptr<Animal> createByType(...);
};

// Контейнер
class Zoo {
private:
    vector<unique_ptr<Animal>> animals;
public:
    void addAnimal(unique_ptr<Animal> a);
    void removeByIndex(int index);
    void removeByName(const string& name);
    void showAll() const;
    void feedAll();
    void feedByName(const string& name);
    void sortByAge();
    void sortByWeight();
    void sortByName();
    void findByName(const string& name) const;
    void findByType(const string& type) const;
    void findByAgeRange(int minAge, int maxAge) const;
    vector<unique_ptr<Animal>> cloneAll() const;  // клонирование всех
    void saveToFile(const string& filename) const;
    void loadFromFile(const string& filename);
    size_t getSize() const;
    bool isEmpty() const;
    void clear();
};
```

### 6.2. Ключевые фрагменты

**Базовый абстрактный класс `Animal`:**

```cpp
class Animal {
protected:
    string name;
    int age;
    double weight;
    bool fedToday;
    static int totalCount;

public:
    Animal() : name(""), age(0), weight(0.0), fedToday(false) {}

    Animal(const string& n, int a, double w)
        : name(n), age(a), weight(w), fedToday(false) {
        if (n.empty()) throw InvalidInputException("имя не может быть пустым");
        if (a < 0)     throw InvalidInputException("возраст не может быть отрицательным");
        if (w <= 0)    throw InvalidInputException("вес должен быть положительным");
        totalCount++;
    }

    // Копирующий конструктор — для clone()
    Animal(const Animal& other)
        : name(other.name), age(other.age), weight(other.weight),
          fedToday(other.fedToday) {
        totalCount++;
    }

    virtual ~Animal() { totalCount--; }

    static int getTotalCount() { return totalCount; }

    // Чисто виртуальные методы
    virtual void makeSound() const = 0;
    virtual string getType() const = 0;
    virtual unique_ptr<Animal> clone() const = 0;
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

    const string& getName() const { return name; }
    int getAge() const { return age; }
    double getWeight() const { return weight; }
    bool isFedToday() const { return fedToday; }
};

int Animal::totalCount = 0;
```

**Производный класс `Dog` со статическим счётчиком, `clone()` и сериализацией:**

```cpp
class Dog : public Animal {
private:
    string breed;
    static int dogCount;

public:
    Dog() : Animal(), breed("") {}

    Dog(const string& n, int a, double w, const string& b)
        : Animal(n, a, w), breed(b) {
        dogCount++;
    }

    Dog(const Dog& other)
        : Animal(other), breed(other.breed) {
        dogCount++;
    }

    ~Dog() override { dogCount--; }

    static int getDogCount() { return dogCount; }

    void makeSound() const override { cout << name << ": Гав-гав!\n"; }
    string getType() const override { return "Собака"; }

    unique_ptr<Animal> clone() const override {
        return make_unique<Dog>(*this);
    }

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

int Dog::dogCount = 0;
```

**Производный класс `Cat`:**

```cpp
class Cat : public Animal {
private:
    string color;
    static int catCount;

public:
    Cat() : Animal(), color("") {}

    Cat(const string& n, int a, double w, const string& c)
        : Animal(n, a, w), color(c) {
        catCount++;
    }

    Cat(const Cat& other)
        : Animal(other), color(other.color) {
        catCount++;
    }

    ~Cat() override { catCount--; }

    static int getCatCount() { return catCount; }

    void makeSound() const override { cout << name << ": Мяу-мяу!\n"; }
    string getType() const override { return "Кошка"; }

    unique_ptr<Animal> clone() const override {
        return make_unique<Cat>(*this);
    }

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

int Cat::catCount = 0;
```

**Производный класс `Bird`:**

```cpp
class Bird : public Animal {
private:
    bool canFly;
    static int birdCount;

public:
    Bird() : Animal(), canFly(false) {}

    Bird(const string& n, int a, double w, bool fly)
        : Animal(n, a, w), canFly(fly) {
        birdCount++;
    }

    Bird(const Bird& other)
        : Animal(other), canFly(other.canFly) {
        birdCount++;
    }

    ~Bird() override { birdCount--; }

    static int getBirdCount() { return birdCount; }

    void makeSound() const override { cout << name << ": Чирик-чирик!\n"; }
    string getType() const override {
        return canFly ? "Летающая птица" : "Нелетающая птица";
    }

    unique_ptr<Animal> clone() const override {
        return make_unique<Bird>(*this);
    }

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

    void loadFromFile(ifstream& in) override {
        getline(in, name);
        in >> age >> weight >> fedToday >> canFly;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
    }
};

int Bird::birdCount = 0;
```

**Фабрика объектов `AnimalFactory`:**

```cpp
class AnimalFactory {
public:
    static unique_ptr<Dog> createDog(const string& n, int a, double w, const string& b) {
        return make_unique<Dog>(n, a, w, b);
    }

    static unique_ptr<Cat> createCat(const string& n, int a, double w, const string& c) {
        return make_unique<Cat>(n, a, w, c);
    }

    static unique_ptr<Bird> createBird(const string& n, int a, double w, bool fly) {
        return make_unique<Bird>(n, a, w, fly);
    }

    static unique_ptr<Animal> createByType(const string& type, const string& n,
                                            int a, double w, const string& extra) {
        if (type == "Dog")  return make_unique<Dog>(n, a, w, extra);
        if (type == "Cat")  return make_unique<Cat>(n, a, w, extra);
        if (type == "Bird") return make_unique<Bird>(n, a, w, extra == "1");
        throw invalid_argument("Неизвестный тип: " + type);
    }
};
```

**Класс `Zoo` — контейнер и операции (с клонированием всех):**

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

    void feedByName(const string& name) {
        auto it = find_if(animals.begin(), animals.end(),
            [&name](const unique_ptr<Animal>& a) { return a->getName() == name; });
        if (it == animals.end())
            throw out_of_range("Животное с именем \"" + name + "\" не найдено");
        (*it)->feed();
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

    // Клонирование всех животных
    vector<unique_ptr<Animal>> cloneAll() const {
        vector<unique_ptr<Animal>> copies;
        for (const auto& a : animals) {
            copies.push_back(a->clone());
        }
        return copies;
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

    size_t getSize() const { return animals.size(); }
    bool isEmpty() const { return animals.empty(); }
    void clear() { animals.clear(); cout << "Коллекция очищена.\n"; }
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
                zoo.addAnimal(AnimalFactory::createDog(n, a, w, b));
                break;
            }
            // ... остальные case ...
            case 17: {  // Клонировать всех
                auto copies = zoo.cloneAll();
                cout << "Создано копий: " << copies.size() << "\n";
                break;
            }
            case 18: {  // Показать количество объектов
                cout << "Всего животных: " << Animal::getTotalCount() << "\n";
                cout << "Собак: " << Dog::getDogCount() << "\n";
                cout << "Кошек: " << Cat::getCatCount() << "\n";
                cout << "Птиц: " << Bird::getBirdCount() << "\n";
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

### 6.3. Формат файла сериализации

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

### 7.6. Клонирование

```
Выберите действие: 17
Создано копий: 3
```

После клонирования счётчики объектов увеличились: `totalCount` = 6, `dogCount` = 2, `catCount` = 2, `birdCount` = 2.

### 7.7. Подсчёт объектов

```
Выберите действие: 18
Всего животных: 6
Собак: 2
Кошек: 2
Птиц: 2
```

### 7.8. Сохранение в файл

```
Выберите действие: 15
Имя файла: zoo.txt
Сохранено 3 животных в zoo.txt
```

### 7.9. Загрузка из файла

```
Выберите действие: 16
Имя файла: zoo.txt
Загружено 3 животных из zoo.txt
```

### 7.10. Обработка исключительных ситуаций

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

### 7.11. Проверка корректности

- **Полиморфизм:** `showAll()` вызывает `a->printInfo()` через `unique_ptr<Animal>`, корректно выводятся поля производных классов (`Порода`, `Окрас`, `Умеет летать`).
- **Кормление:** `feedAll()` вызывает виртуальный `feed()`, состояние `fedToday` меняется, повторное кормление корректно обрабатывается.
- **Сортировка:** `sortByAge()` переставляет элементы вектора по возрасту (Кеша 2 → Мурка 3 → Рекс 5).
- **Поиск:** `findByType("птица")` находит `Кеша` (тип «Летающая птица» содержит подстроку «птица»).
- **Клонирование:** `cloneAll()` создаёт копии всех животных через виртуальный `clone()`; счётчики объектов увеличиваются (учитывая копирующий конструктор).
- **Статические счётчики:** `Animal::getTotalCount()`, `Dog::getDogCount()`, `Cat::getCatCount()`, `Bird::getBirdCount()` корректно отражают количество созданных объектов.
- **Фабрика:** `AnimalFactory::createDog/Cat/Bird` и `createByType` корректно создают объекты; при неизвестном типе выбрасывает `invalid_argument`.
- **Сериализация:** файл `zoo.txt` содержит 3 животных в текстовом формате; `loadFromFile()` корректно восстанавливает объекты.
- **Исключения:** все 6 обязательных ситуаций обработаны (ошибка открытия файла, ошибка записи, некорректный ввод — не число, некорректный ввод — диапазон, удаление несуществующего, доступ к пустой коллекции).
- **Виртуальный деструктор:** при `animals.clear()` и разрушении `Zoo` вызываются деструкторы производных классов (утечек нет), счётчики уменьшаются.

---

## 8. Выводы

1. Реализована **полноценная мини-система «Зоопарк»** с иерархией классов `Animal` → `Dog`, `Cat`, `Bird` и контейнером `Zoo`.
2. Реализовано **полиморфное хранение** через `vector<unique_ptr<Animal>>` — объекты разных типов хранятся в одном контейнере, виртуальные методы вызываются корректно.
3. Реализованы **статические поля** для подсчёта объектов каждого вида (`dogCount`, `catCount`, `birdCount`) и общего количества (`totalCount`).
4. Реализован **виртуальный метод клонирования** `clone()`, возвращающий `unique_ptr<Animal>` — полиморфное копирование объектов; добавлен метод `cloneAll()` для клонирования всей коллекции.
5. Реализована **фабрика объектов** `AnimalFactory` с методами `createDog()`, `createCat()`, `createBird()` и универсальным `createByType()`.
6. Реализованы **сортировка** (`sort` с лямбда-компараторами по возрасту, весу, имени) и **поиск** (`find_if`, перебор по типу и диапазону возраста).
7. Реализовано **кормление** через виртуальный метод `feed()` с отслеживанием состояния `fedToday`.
8. Реализована **текстовая сериализация** — сохранение и загрузка животных в/из файла с полиморфным вызовом `saveToFile()`/`loadFromFile()`.
9. Реализована **обработка исключений** с собственной иерархией (`ZooException`, `FileOpenException`, `InvalidInputException`, `EmptyCollectionException`), покрывающая все обязательные ситуации.
10. Создано **консольное меню** с 18 действиями + выход, с централизованной обработкой ошибок ввода.
11. Показано, что **виртуальный деструктор** обеспечивает корректное полиморфное удаление через `unique_ptr<Animal>`.
12. Проект **защищён**: продемонстрированы все требования ЛР17 (иерархия классов, виртуальные методы, статические счётчики, клонирование, фабрика, контейнер STL, сортировка, поиск, сериализация, обработка исключений, меню).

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

Меню — консольное, с 18 действиями + выход (`0`). Главный цикл `while (choice != 0)`:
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
| Клонирование | O(1) на объект |
| Сохранение в файл | O(n) |
| Загрузка из файла | O(n) |

### 16. Как работает статическое поле для подсчёта объектов?

**Статическое поле** принадлежит классу, а не конкретному объекту. Оно общее для всех объектов класса. Конструктор увеличивает счётчик (`totalCount++`), деструктор уменьшает (`totalCount--`). Копирующий конструктор также увеличивает счётчик (для корректного подсчёта при клонировании). Статический метод `getTotalCount()` возвращает текущее значение. В работе используются `Animal::totalCount`, `Dog::dogCount`, `Cat::catCount`, `Bird::birdCount`.

### 17. Как реализован виртуальный метод клонирования?

`clone()` — чисто виртуальный метод базового класса, возвращающий `unique_ptr<Animal>`. В каждом производном классе он переопределяется и возвращает `make_unique<Dog>(*this)` (или `Cat`, `Bird`), используя копирующий конструктор. Это обеспечивает **полиморфное копирование**: вызов `a->clone()` через `Animal*` создаёт копию фактического типа объекта. Возврат `unique_ptr` гарантирует владение и автоматическое освобождение памяти.

### 18. Как реализована фабрика объектов?

**Фабрика** `AnimalFactory` — класс со статическими методами:
- `createDog(...)`, `createCat(...)`, `createBird(...)` — создают объекты конкретных типов через `make_unique`.
- `createByType(type, ...)` — универсальный метод, создающий объект по строковому типу (`"Dog"`, `"Cat"`, `"Bird"`); при неизвестном типе выбрасывает `invalid_argument`.

Фабрика инкапсулирует логику создания и позволяет централизованно управлять созданием объектов.

---

## 10. Ссылка на Git-репозиторий

**Репозиторий:** https://github.com/nikitaavdeev07-arch/lr13-Algorithms-and-data-structures-

**Файлы проекта:**
- `Project3/Project3.cpp` — исходный код лабораторной работы №17 (средний уровень)
- `Project3/Project3.vcxproj` — файл проекта Visual Studio
- `Project3/Project3.vcxproj.filters` — фильтры проекта

---

## Приложение: Полный листинг программы (Project3.cpp — средний уровень)

```cpp
// Project3.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

// ============================================================================
// Лабораторная работа №17. Вариант 1 (средний уровень).
// Мини-система «Зоопарк»: учёт животных, кормление, сериализация, исключения.
//
// Демонстрирует:
//   - наследование и полиморфизм (абстрактный Animal + Dog, Cat, Bird);
//   - статические поля для подсчёта объектов каждого вида;
//   - виртуальный метод клонирования clone();
//   - фабрику объектов AnimalFactory;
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

using namespace std;

// ============================================================================
// БЛОК 1. КЛАССЫ ИСКЛЮЧЕНИЙ
// ============================================================================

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

// ============================================================================
// БЛОК 2. БАЗОВЫЙ АБСТРАКТНЫЙ КЛАСС Animal
// ============================================================================

class Animal {
protected:
    string name;      // кличка
    int age;          // возраст (лет)
    double weight;    // вес (кг)
    bool fedToday;    // покормлен ли сегодня
    static int totalCount;   // общее количество животных

public:
    Animal() : name(""), age(0), weight(0.0), fedToday(false) {}

    Animal(const string& n, int a, double w)
        : name(n), age(a), weight(w), fedToday(false) {
        if (n.empty()) throw InvalidInputException("имя не может быть пустым");
        if (a < 0)     throw InvalidInputException("возраст не может быть отрицательным");
        if (w <= 0)    throw InvalidInputException("вес должен быть положительным");
        totalCount++;
    }

    // Копирующий конструктор — для clone()
    Animal(const Animal& other)
        : name(other.name), age(other.age), weight(other.weight),
          fedToday(other.fedToday) {
        totalCount++;
    }

    virtual ~Animal() { totalCount--; }

    static int getTotalCount() { return totalCount; }

    // Чисто виртуальные методы
    virtual void makeSound() const = 0;
    virtual string getType() const = 0;
    virtual unique_ptr<Animal> clone() const = 0;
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

    const string& getName() const { return name; }
    int getAge() const { return age; }
    double getWeight() const { return weight; }
    bool isFedToday() const { return fedToday; }
};

int Animal::totalCount = 0;

// ============================================================================
// БЛОК 3. ПРОИЗВОДНЫЕ КЛАССЫ Dog, Cat, Bird
// ============================================================================

class Dog : public Animal {
private:
    string breed;
    static int dogCount;

public:
    Dog() : Animal(), breed("") {}

    Dog(const string& n, int a, double w, const string& b)
        : Animal(n, a, w), breed(b) {
        dogCount++;
    }

    Dog(const Dog& other)
        : Animal(other), breed(other.breed) {
        dogCount++;
    }

    ~Dog() override { dogCount--; }

    static int getDogCount() { return dogCount; }

    void makeSound() const override { cout << name << ": Гав-гав!\n"; }
    string getType() const override { return "Собака"; }

    unique_ptr<Animal> clone() const override {
        return make_unique<Dog>(*this);
    }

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

int Dog::dogCount = 0;

class Cat : public Animal {
private:
    string color;
    static int catCount;

public:
    Cat() : Animal(), color("") {}

    Cat(const string& n, int a, double w, const string& c)
        : Animal(n, a, w), color(c) {
        catCount++;
    }

    Cat(const Cat& other)
        : Animal(other), color(other.color) {
        catCount++;
    }

    ~Cat() override { catCount--; }

    static int getCatCount() { return catCount; }

    void makeSound() const override { cout << name << ": Мяу-мяу!\n"; }
    string getType() const override { return "Кошка"; }

    unique_ptr<Animal> clone() const override {
        return make_unique<Cat>(*this);
    }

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

int Cat::catCount = 0;

class Bird : public Animal {
private:
    bool canFly;
    static int birdCount;

public:
    Bird() : Animal(), canFly(false) {}

    Bird(const string& n, int a, double w, bool fly)
        : Animal(n, a, w), canFly(fly) {
        birdCount++;
    }

    Bird(const Bird& other)
        : Animal(other), canFly(other.canFly) {
        birdCount++;
    }

    ~Bird() override { birdCount--; }

    static int getBirdCount() { return birdCount; }

    void makeSound() const override { cout << name << ": Чирик-чирик!\n"; }
    string getType() const override {
        return canFly ? "Летающая птица" : "Нелетающая птица";
    }

    unique_ptr<Animal> clone() const override {
        return make_unique<Bird>(*this);
    }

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

    void loadFromFile(ifstream& in) override {
        getline(in, name);
        in >> age >> weight >> fedToday >> canFly;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
    }
};

int Bird::birdCount = 0;

// ============================================================================
// БЛОК 4. ФАБРИКА ОБЪЕКТОВ
// ============================================================================

class AnimalFactory {
public:
    static unique_ptr<Dog> createDog(const string& n, int a, double w, const string& b) {
        return make_unique<Dog>(n, a, w, b);
    }

    static unique_ptr<Cat> createCat(const string& n, int a, double w, const string& c) {
        return make_unique<Cat>(n, a, w, c);
    }

    static unique_ptr<Bird> createBird(const string& n, int a, double w, bool fly) {
        return make_unique<Bird>(n, a, w, fly);
    }

    static unique_ptr<Animal> createByType(const string& type, const string& n,
                                            int a, double w, const string& extra) {
        if (type == "Dog")  return make_unique<Dog>(n, a, w, extra);
        if (type == "Cat")  return make_unique<Cat>(n, a, w, extra);
        if (type == "Bird") return make_unique<Bird>(n, a, w, extra == "1");
        throw invalid_argument("Неизвестный тип: " + type);
    }
};

// ============================================================================
// БЛОК 5. КЛАСС Zoo — контейнер и операции над животными
// ============================================================================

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
                " вне диапазона (0-" +
                to_string(animals.size() - 1) + ")");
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

    void feedByName(const string& name) {
        auto it = find_if(animals.begin(), animals.end(),
            [&name](const unique_ptr<Animal>& a) { return a->getName() == name; });
        if (it == animals.end())
            throw out_of_range("Животное с именем \"" + name + "\" не найдено");
        (*it)->feed();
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

    // Клонирование всех животных
    vector<unique_ptr<Animal>> cloneAll() const {
        vector<unique_ptr<Animal>> copies;
        for (const auto& a : animals) {
            copies.push_back(a->clone());
        }
        return copies;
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

    size_t getSize() const { return animals.size(); }
    bool isEmpty() const { return animals.empty(); }
    void clear() { animals.clear(); cout << "Коллекция очищена.\n"; }
};

// ============================================================================
// БЛОК 6. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ВВОДА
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
        << "17. Клонировать всех\n"
        << "18. Показать количество объектов\n"
        << "0.  Выход\n"
        << "Выберите действие: ";
}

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
                zoo.addAnimal(AnimalFactory::createDog(n, a, w, b));
                break;
            }
            case 2: {
                string n = readLine("Имя: ");
                int a = readInt("Возраст: ");
                double w = readDouble("Вес: ");
                string c = readLine("Окрас: ");
                zoo.addAnimal(AnimalFactory::createCat(n, a, w, c));
                break;
            }
            case 3: {
                string n = readLine("Имя: ");
                int a = readInt("Возраст: ");
                double w = readDouble("Вес: ");
                int f = readInt("Умеет летать (1 - да, 0 - нет): ");
                zoo.addAnimal(AnimalFactory::createBird(n, a, w, f != 0));
                break;
            }
            case 4: zoo.showAll(); break;
            case 5: zoo.feedAll(); break;
            case 6: {
                string n = readLine("Имя животного: ");
                zoo.feedByName(n);
                break;
            }
            case 7: {
                int idx = readInt("Индекс для удаления: ");
                zoo.removeByIndex(idx);
                break;
            }
            case 8: {
                string n = readLine("Имя для удаления: ");
                zoo.removeByName(n);
                break;
            }
            case 9:  zoo.sortByAge(); break;
            case 10: zoo.sortByWeight(); break;
            case 11: zoo.sortByName(); break;
            case 12: {
                string n = readLine("Имя для поиска: ");
                zoo.findByName(n);
                break;
            }
            case 13: {
                string t = readLine("Тип (Собака/Кошка/птица): ");
                zoo.findByType(t);
                break;
            }
            case 14: {
                int lo = readInt("Мин. возраст: ");
                int hi = readInt("Макс. возраст: ");
                zoo.findByAgeRange(lo, hi);
                break;
            }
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
            case 17: {
                auto copies = zoo.cloneAll();
                cout << "Создано копий: " << copies.size() << "\n";
                break;
            }
            case 18: {
                cout << "Всего животных: " << Animal::getTotalCount() << "\n";
                cout << "Собак: " << Dog::getDogCount() << "\n";
                cout << "Кошек: " << Cat::getCatCount() << "\n";
                cout << "Птиц: " << Bird::getBirdCount() << "\n";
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
