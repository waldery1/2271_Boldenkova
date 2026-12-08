# Языки программирования
## Лабораторная работа 12

**Первые шесть заданий требуется выполнить на языке С++.**

### Задание 1 **(2)**

*Запишите класс* **box** *с тремя скрытыми полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Добавьте в класс инициализирующий
конструктор. Найдите размер одного объекта этого класса с
использованием* **sizeof**.

Скрытые поля объявляются в разделе `private`. Для полей с плавающей точкой берем тип `double` (каждое поле занимает 8 байт). Инициализирующий конструктор размещаем в разделе `public` и инициализируем поля списком инициализации:

```
#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double _length, double _widht, double _height)
        : length(_length), widht(_widht), height(_height) {}
};

int main() {
    box b(2.0, 3.0, 4.0);
    std::cout << sizeof(b) << std::endl;
    return 0;
}
```

Программа выведет **`24`**, так как в объекте последовательно располагаются три поля типа `double` по 8 байт каждое ($3 \cdot 8 = 24$ байта).

### Задание 2 **(2)**

*Добавьте в класс методы для вычисления объема коробки и
площади поверхности всех граней. Напишите программу, тестирующую
работу методов. Проверьте, изменился ли размер одного объекта этого
класса. Объясните результат*

Добавим в открытую часть `public` два метода: `volume()` (объем: $a \cdot b \cdot c$) и `surface_area()` (площадь поверхности: $2(ab + bc + ac)$).

```
#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double _length, double _widht, double _height)
        : length(_length), widht(_widht), height(_height) {}

    double volume() {
        return length * widht * height;
    }

    double surface_area() {
        return 2 * (length * widht + widht * height + length * height);
    }
};

int main() {
    box b(2.0, 3.0, 4.0);
    std::cout << "Volume: " << b.volume() << std::endl;
    std::cout << "Surface area: " << b.surface_area() << std::endl;
    std::cout << "Sizeof: " << sizeof(b) << std::endl;
    return 0;
}
```

Нет, размер объекта не изменился и по-прежнему равен **`24`** байтам. Методы класса в сам объект не включаются — они хранятся в памяти отдельно в единственном экземпляре для всего класса, а при вызове просто получают скрытый указатель `this` на конкретный объект с данными.

### Задание 3 **(2)**

*Создайте два объекта* **x** *и* **y** *класса* **box** *в куче. Напишите
программу, для проверки работы методов, которая будет использовать
оба объекта. Не забывайте, что объекты созданные в куче следует
освобождать.*

*В отчет запишите отличия программы на С++ от аналогичной программы на Java.*

Объекты в куче создаются оператором `new`, обращение к их методам идет через оператор `->`, а в конце память обязательно освобождается оператором `delete`:

```
#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
public:
    box(double _length, double _widht, double _height)
        : length(_length), widht(_widht), height(_height) {}

    double volume() {
        return length * widht * height;
    }

    double area() {
        return 2 * (length * widht + widht * height + length * height);
    }
};

int main() {
    box *x = new box(2.0, 3.0, 4.0);
    box *y = new box(1.0, 5.0, 10.0);

    std::cout << "x volume: " << x->volume() << ", area: " << x->area() << std::endl;
    std::cout << "y volume: " << y->volume() << ", area: " << y->area() << std::endl;

    delete x;
    delete y;
    return 0;
}
```

Отличия программы на C++ от аналогичной программы на Java:

1. **Управление памятью:** В C++ программист сам вручную освобождает память в куче с помощью оператора `delete` (иначе будет утечка памяти). В Java есть автоматическая сборка мусора (Garbage Collector), поэтому удалять объекты вручную не нужно — они удаляются сами, когда на них не остается ссылок.
2. **Указатели и ссылки:** В C++ переменные `x` и `y` — это явные указатели (`box *x`), и для вызова методов используется стрелка `x->volume()`. В Java все объекты и так создаются только в динамической памяти и хранятся через ссылки, поэтому звездочки не пишутся, а доступ к методам идет через точку (`x.volume()`).
3. **Размещение объектов:** В C++ объекты можно создавать не только в куче через `new`, но и на стеке или в статической памяти (`box x(2, 3, 4);`), а в Java объекты создаются исключительно в динамической памяти.

### Задание 4 **(2)**

*Добавьте в класс одно статическое поле и метод для вывода
адресов всех четырех полей. Создайте три объекта этого класса в
куче, в статической памяти и на стеке. Выведите адреса полей.
Объясните результат.*

Статическое поле объявляется внутри класса со словом `static`, а его определение и инициализация записываются вне класса через спецификатор `box::`.

```
#include <iostream>

class box {
private:
    double length;
    double widht;
    double height;
    static int count;
public:
    box(double l, double w, double h) : length(l), widht(w), height(h) {}

    void print_addresses() {
        std::cout << "length: " << &length << std::endl;
        std::cout << "widht:  " << &widht << std::endl;
        std::cout << "height: " << &height << std::endl;
        std::cout << "count:  " << &count << std::endl;
    }
};

int box::count = 0;

int main() {
    box *h = new box(1, 2, 3);
    static box s(4, 5, 6);
    box st(7, 8, 9);

    std::cout << "Heap:" << std::endl;
    h->print_addresses();

    std::cout << "Static:" << std::endl;
    s.print_addresses();

    std::cout << "Stack:" << std::endl;
    st.print_addresses();

    delete h;
    return 0;
}
```

**Объяснение результата:**

1. Обычные поля `length`, `widht`, `height` у каждого из трех объектов имеют свои собственные адреса (в куче, в статической области и на стеке соответственно), и внутри каждого объекта они идут строго подряд с шагом 8 байт.
2. Статическое поле `count` у всех трех объектов имеет один и тот же адрес, причем этот адрес находится в статической области памяти (рядом с полями `static_box`), потому что статическое поле принадлежит всему классу целиком и существует в единственном экземпляре.

### Задание 5 **(2)**

*Напишите программу, которая продемонстрирует разницу между
присваиванием* `x=y` *и* `*x=*y`.

Для демонстрации создадим два объекта класса `box` в куче через указатели `x` и `y`.

```
#include <iostream>

class box {
public:
    double length, widht, height;
    box(double l, double w, double h) : length(l), widht(w), height(h) {}
};

int main() {
    box *x = new box(1, 1, 1);
    box *y = new box(5, 5, 5);

    *x = *y;
    std::cout << x->length << " " << y->length << std::endl;
    std::cout << x << " " << y << std::endl;

    box *z = new box(2, 2, 2);
    x = y;
    std::cout << x->length << " " << y->length << std::endl;
    std::cout << x << " " << y << std::endl;

    delete y;
    delete z;
    return 0;
}
```

* При `*x = *y` указатели разыменовываются, и срабатывает присваивающий конструктор: все поля объекта `y` копируются в поля объекта `x`. Сами объекты в куче остаются разными, и адреса в `x` и `y` не совпадают.
* При `x = y` копируется сам адрес из указателя `y` в указатель `x`. Теперь оба указателя имеют одинаковый адрес и указывают на один и тот же объект в куче (а на первый объект `box(1, 1, 1)` указатель теряется).

### Задание 6 **(3)**

*Запишите класс* **rational** *(рациональное число, представленное в
виде дроби).*

```
class rational {
private :
    long long nom;
    unsigned long long denom;
};
```

*Добавьте в класс конструкторы так, чтобы:*

* *по умолчанию дробь инициализировалась как* `0/1`;
* *работала инициализация* `rational r = 3;`;
* *работала инициализация* `rational r(-2, 3);`;
* *работала инициализация* `rational t = r;`.

Для этого в разделе `public` нужно написать три конструктора (по умолчанию, от одного числа и от двух чисел), а присваивающий конструктор `rational(const rational &other)` (или создаваемый компилятором автоматически) обеспечит работу `rational t = r;`:

```
#include <iostream>

class rational {
private:
    long long nom;
    unsigned long long denom;
public:
    rational() : nom(0), denom(1) {}
    rational(long long n) : nom(n), denom(1) {}
    rational(long long n, unsigned long long d) : nom(n), denom(d) {}
    rational(const rational &r) : nom(r.nom), denom(r.denom) {}

    void print() {
        std::cout << nom << "/" << denom << std::endl;
    }
};

int main() {
    rational a;
    rational r = 3;
    rational b(-2, 3);
    rational t = r;

    a.print();
    r.print();
    b.print();
    t.print();
    return 0;
}
```

### Задание 7 **(2)**

*Напишите программу на Python в которой будет определяться
класс* **Point** *с двумя полями* **x** *и* **y**. *Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
точки.*

*Напишите программу для проверки работы методов.*

*Выведите словарь полей объекта и ссылку на класс объекта, используя*
**__dict__** *и* **__class__**.

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

```
class Point:
    def __init__(self, _x, _y):
        self.x = _x
        self.y = _y

    def __str__(self):
        return '(' + str(self.x) + ', ' + str(self.y) + ')'

p = Point(3, 5)
print(p)
print(p.__dict__)
print(p.__class__)
```

1. Каждый объект в Python внутри устроен как обычный словарь из его полей данных, доступ к которому можно получить через атрибут `__dict__` (выведет `{'x': 3, 'y': 5}`).
2. Каждый объект хранит внутри себя прямую ссылку на свой класс в атрибуте `__class__` (выведет `<class '__main__.Point'>`), через которую Python находит методы класса (такие как `__str__`).
3. Сам класс `Point` в Python также является объектом (экземпляром метакласса `type`).

### Задание 8 **(2)**

*Напишите программу на Python в которой будет определяться класс*
**Rectangle** *с двумя полями типа* **Point**. *Точки задают левый верхний
и правый нижний угол прямоугольника. Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
прямоугольника.*

*Напишите программу для проверки работы методов.*

```
class Point:
    def __init__(self, _x, _y):
        self.x = _x
        self.y = _y

    def __str__(self):
        return '(' + str(self.x) + ', ' + str(self.y) + ')'

class Rectangle:
    def __init__(self, _p1, _p2):
        self.p1 = _p1
        self.p2 = _p2

    def __str__(self):
        return 'Rectangle: ' + str(self.p1) + ' - ' + str(self.p2)

r = Rectangle(Point(1, 5), Point(6, 2))
print(r)
```

### Задание 9 **(2)**

*Добавьте в класс функцию для вычисления площади
прямоугольника. Функцию следует добавить не в момент
определения класса, а в процессе работы программы.*

*Проверьте работоспособность функции.*

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

В Python можно написать обычную функцию с первым параметром `self`, а затем присвоить ее как атрибут классу `Rectangle` прямо во время выполнения программы:

```
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return "(" + str(self.x) + ", " + str(self.y) + ")"

class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2

    def __str__(self):
        return "Rectangle: " + str(self.p1) + " - " + str(self.p2)

def rect_area(self):
    w = abs(self.p2.x - self.p1.x)
    h = abs(self.p1.y - self.p2.y)
    return w * h

Rectangle.area = rect_area

r = Rectangle(Point(1, 5), Point(6, 2))
print(r.area())
```

В Python класс не является жестко зафиксированным шаблоном, как в C++. Класс — это динамический объект, который хранит свои методы в словаре, поэтому состав методов класса можно менять прямо в ходе работы программы. При этом функция, добавленная в класс, автоматически становится методом для всех уже созданных и будущих объектов этого класса и при вызове `r.area()` первым аргументом получает ссылку `self` на сам объект `r`.

### Задание 10 **(2)**

*Добавьте в программу класс* **Segment** *с двумя полями типа*
**Point**. *Точки задают концы отрезка. Класс должен содержать
конструктор, метод* **__str__** *для создания текстового представления
отрезка и метод* **length** *для нахождения длины отрезка.*

*Напишите программу для проверки работы методов.*

*Измените тип ранее созданного объекта класса* **Rectangle** *на* **Segment**.
*Объект должен создаваться с типом* **Rectangle**, *а после изменить тип
на* **Segment**.

*Проверьте работу методов до и после изменения типа.*

Принадлежность объекта к классу в Python определяется его ссылкой `__class__`. Если заменить `obj.__class__ = Segment`, объект сменит свой тип и начнет использовать методы класса `Segment` (а поля `p1` и `p2` у него уже есть в словаре `__dict__`):

```
import math

class Point:
    def __init__(self, _x, _y):
        self.x = _x
        self.y = _y

    def __str__(self):
        return '(' + str(self.x) + ', ' + str(self.y) + ')'

class Rectangle:
    def __init__(self, _p1, _p2):
        self.p1 = _p1
        self.p2 = _p2

    def __str__(self):
        return 'Rectangle: ' + str(self.p1) + ' - ' + str(self.p2)

class Segment:
    def __init__(self, _p1, _p2):
        self.p1 = _p1
        self.p2 = _p2

    def __str__(self):
        return 'Segment: ' + str(self.p1) + ' - ' + str(self.p2)

    def length(self):
        dx = self.p2.x - self.p1.x
        dy = self.p2.y - self.p1.y
        return math.sqrt(dx * dx + dy * dy)

# Проверка класса Segment
s = Segment(Point(0, 0), Point(3, 4))
print(s)
print('Length:', s.length())

# Создаем объект как Rectangle
obj = Rectangle(Point(0, 0), Point(3, 4))
print(obj)

# Меняем тип объекта на Segment
obj.__class__ = Segment
print(obj)
print('Length:', obj.length())
```