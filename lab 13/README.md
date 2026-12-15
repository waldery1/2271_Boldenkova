# Языки программирования

## Лабораторная работа 13

**Основные задания этой работы требуется выполнить на языке С++.**

### Задание 1 **(2)**

*Запишите класс* **box** *с тремя защищенными полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Защищенные поля задаются с использованием ключевого
слова* **protected:**.

*В первой строке файла с определением класса запишите директиву для запрета повторного включения*

```
#pragma once

```

*Добавьте в класс инициализирующий
конструктор и метод* **volume** *для вычисления объема коробки.*

*Добавьте в класс метод* **addr** *для вывода адреса объекта и адресов всех его полей.*

*Добавьте в класс метод* **print** *для вывода размеров коробки.*

*Проверьте работу методов. Вызовите методы базового класса у объекта.*

*Выведите размер объекта в байтах.*

Поля делаем защищенными (`protected:`), чтобы они были скрыты от внешнего кода, но к ним имели прямой доступ классы-наследники. В методе `addr()` выводим указатель `this` (адрес самого объекта) и адреса всех трех полей:

```
// box.h
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double widht;
    double height;
public:
    box(double _length, double _widht, double _height)
        : length(_length), widht(_widht), height(_height) {}

    double volume() {
        return length * widht * height;
    }

    void addr() {
        std::cout << "object: " << this << std::endl;
        std::cout << "length: " << &length << std::endl;
        std::cout << "widht:  " << &widht << std::endl;
        std::cout << "height: " << &height << std::endl;
    }

    void print() {
        std::cout << length << " " << widht << " " << height << std::endl;
    }
};

```

Проверка работы в `main.cpp`:

```
#include <iostream>
#include "box.h"

int main() {
    box b(2.0, 3.0, 4.0);
    b.print();
    std::cout << "Volume: " << b.volume() << std::endl;
    b.addr();
    std::cout << "Sizeof: " << sizeof(b) << std::endl;
    return 0;
}

```

Размер объекта равен **`24`** байтам, так как в нем лежат три поля типа `double` по 8 байт каждое ($3 \cdot 8 = 24$).

### Задание 2 **(2)**

*Запишите класс* **extbox**, *наследующий класс* **box**. *Добавьте в новый класс еще одно поле*
**thickness**. *Добавьте в класс инициализирующий конструктор. Переопределите метод* **volume**,
*чтобы объем коробки считался с учетом толщины.*

*Переопределите методы* **addr** *и* **print** *так, чтобы они работали со всеми полями класса наследника, но при этом
использовали методы класса предка.*

*Проверьте работу методов.*

Класс `extbox` наследуется открыто: `class extbox : public box`. В инициализирующем конструкторе сначала вызываем конструктор базового класса `box(...)`, а затем инициализируем `thickness`. В переопределенных методах `addr()` и `print()` вызываем методы предка через оператор разрешения области видимости `box::addr()` и `box::print()`:

```
// extbox.h
#pragma once
#include <iostream>
#include "box.h"

class extbox : public box {
protected:
    double thickness;
public:
    extbox(double _length, double _widht, double _height, double _thickness)
        : box(_length, _widht, _height), thickness(_thickness) {}

    double volume() {
        return (length - 2 * thickness) * (widht - 2 * thickness) * (height - 2 * thickness);
    }

    void addr() {
        box::addr();
        std::cout << "thickness: " << &thickness << std::endl;
    }

    void print() {
        box::print();
        std::cout << "thickness: " << thickness << std::endl;
    }
};

```

Проверка в `main.cpp`:

```
#include <iostream>
#include "extbox.h"

int main() {
    extbox eb(10.0, 6.0, 4.0, 1.0);
    eb.print();
    std::cout << "Volume: " << eb.volume() << std::endl;
    eb.addr();
    return 0;
}

```

### Задание 3 **(2)**

*Создайте по два объекта классов* **box** *и* **extbox** *на стеке и в куче. Выведите адреса
самих объектов и адреса их полей. Проверьте работу метода* **volume**.
*Найдите размер объектов. Нарисуйте расположение полей объектов в памяти.*

*В отчет запишите выводы.*

```
#include <iostream>
#include "box.h"
#include "extbox.h"

int main() {
    box b_stack(2, 3, 4);
    box *b_heap = new box(2, 3, 4);

    extbox eb_stack(10, 6, 4, 1);
    extbox *eb_heap = new extbox(10, 6, 4, 1);

    std::cout << "--- box stack (size = " << sizeof(b_stack) << ", vol = " << b_stack.volume() << ") ---" << std::endl;
    b_stack.addr();

    std::cout << "--- box heap (size = " << sizeof(*b_heap) << ", vol = " << b_heap->volume() << ") ---" << std::endl;
    b_heap->addr();

    std::cout << "--- extbox stack (size = " << sizeof(eb_stack) << ", vol = " << eb_stack.volume() << ") ---" << std::endl;
    eb_stack.addr();

    std::cout << "--- extbox heap (size = " << sizeof(*eb_heap) << ", vol = " << eb_heap->volume() << ") ---" << std::endl;
    eb_heap->addr();

    delete b_heap;
    delete eb_heap;
    return 0;
}

```

**Расположение полей объектов в памяти (один блок = 8 байт):**

Для объекта `box` (размер 24 байта):

```
[ length (8 байт) | widht (8 байт) | height (8 байт) ]
^
адрес объекта (this) и &length совпадают

```

Для объекта `extbox` (размер 32 байта):

```
[ length (8 байт) | widht (8 байт) | height (8 байт) | thickness (8 байт) ]
^
адрес объекта (this) и &length совпадают

```

**Выводы:**

1. При единичном наследовании новые поля подкласса (`thickness`) располагаются в памяти строго **после** полей суперкласса (`length`, `widht`, `height`).

2. Размер `box` равен 24 байтам, а размер `extbox` — 32 байтам ($24 + 8 = 32$).

3. Адрес самого объекта (`this`) всегда совпадает с адресом его самого первого поля (`length`).

4. Объекты на стеке и в куче имеют одинаковое внутреннее строение и одинаковый размер, но находятся в разных областях памяти (на стеке и в динамической памяти).

### Задание 4 **(2)**

*Измените создание одного из объектов* **extbox** *так, чтобы он создавался в куче через указатель на* **box**.

```
box *y = new extbox(10, 6, 3, 1);

```

*Найдите объемы коробок, используя метод* **volume**. *Проверьте, какие из методов были вызваны.*

*Как компилятор определяет из какого класса следует вызвать метод?*

*В отчет запишите выводы.*

```
#include <iostream>
#include "box.h"
#include "extbox.h"

int main() {
    box *x = new box(10, 6, 3);
    box *y = new extbox(10, 6, 3, 1);

    std::cout << "x volume: " << x->volume() << std::endl;
    std::cout << "y volume: " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}

```

**Какие методы были вызваны и как компилятор это определяет:**
В обоих случаях (`x->volume()` и `y->volume()`) программа выведет **`180`** ($10 \cdot 6 \cdot 3$), то есть для объекта `y` тоже вызвался метод `box::volume()` без учета толщины стенок!

**Выводы:**
По лекции, так как метод `volume()` не объявлен виртуальным, используется **раннее связывание** (на этапе трансляции). Компилятор определяет вызываемую функцию не по тому, какой объект реально лежит в памяти, а строго по **объявленному типу указателя**. Поскольку указатель `y` имеет тип `box*`, компилятор подставляет вызов `box::volume()`.

### Задание 5 **(2)**

*Измените класс* **box** *из предыдущего задания, сделав метод* **volume** *виртуальным.*

* *Проверьте, как изменились адреса объектов* **box** *и* **extbox** *и адреса их полей.
  Изменился ли размер объектов?*

* *Нарисуйте расположение полей объектов в памяти.*

* *Проверьте изменился ли вызываемый метод* **volume**.

*В отчет запишите выводы.*

Добавляем ключевое слово `virtual` перед методом `volume()` в классе `box` (а также виртуальный деструктор `virtual ~box() {}`, чтобы корректно удалять объекты через указатель базового класса):

```
// box.h
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double widht;
    double height;
public:
    box(double _length, double _widht, double _height)
        : length(_length), widht(_widht), height(_height) {}

    virtual ~box() {}

    virtual double volume() {
        return length * widht * height;
    }

    void addr() {
        std::cout << "object: " << this << std::endl;
        std::cout << "length: " << &length << std::endl;
        std::cout << "widht:  " << &widht << std::endl;
        std::cout << "height: " << &height << std::endl;
    }

    void print() {
        std::cout << length << " " << widht << " " << height << std::endl;
    }
};

```

**Расположение полей объектов в памяти (один блок = 8 байт):**

Для объекта `box` (размер стал 32 байта):

```
[ vptr (8 байт) | length (8 байт) | widht (8 байт) | height (8 байт) ]
^               ^
this            &length (смещено на +8 байт)

```

Для объекта `extbox` (размер стал 40 байт):

```
[ vptr (8 байт) | length (8 байт) | widht (8 байт) | height (8 байт) | thickness (8 байт) ]
^               ^
this            &length (смещено на +8 байт)

```

**Выводы:**

1. **Размер и адреса полей:** Размер каждого объекта увеличился на **8 байт** (на 64-битной системе): `box` стал весить **32 байта** вместо 24, а `extbox` — **40 байт** вместо 32. Это произошло потому, что в самом начале объекта появилось скрытое служебное поле (указатель на таблицу виртуальных методов / идентификатор класса), из-за чего адрес первого поля `&length` теперь больше адреса самого объекта `this` на 8 байт.

2. **Вызываемый метод:** Теперь работает **позднее связывание** (на этапе выполнения). При вызове `y->volume()` программа смотрит на реальный тип объекта в памяти (`extbox`), поэтому вызывается `extbox::volume()`, и выводится правильный объем с учетом толщины: $(10 - 2) \cdot (6 - 2) \cdot (3 - 2) = 8 \cdot 4 \cdot 1 =$ **`32`**.

### Задание 6 **(3)**

*Напишите программу, в которой будет создаваться вектор из 8 объектов классов* **box** *и* **extbox**.
*В векторе должны храниться указатели на объекты различных классов. Далее требуется упорядочить коробки
в векторе по возрастанию их объема.* *После сортировки программа должна выводить размеры коробок.*

Так как в базовом классе `box` метод `volume()` виртуальный, мы можем сделать виртуальным и метод `print()`, чтобы при обходе отсортированного вектора через указатели `box*` у каждого объекта печатались все его размеры (включая толщину для `extbox`). Для сортировки используем стандартную функцию `std::sort` с лямбда-функцией:

```
#include <iostream>
#include <vector>
#include <algorithm>
#include "box.h"
#include "extbox.h"

int main() {
    std::vector<box*> v;
    v.push_back(new box(5, 5, 5));
    v.push_back(new extbox(10, 6, 4, 1));
    v.push_back(new box(1, 2, 3));
    v.push_back(new extbox(6, 6, 6, 2));
    v.push_back(new box(4, 4, 2));
    v.push_back(new extbox(8, 5, 5, 1));
    v.push_back(new box(2, 2, 2));
    v.push_back(new extbox(5, 5, 5, 1));

    std::sort(v.begin(), v.end(), [](box *a, box *b) {
        return a->volume() < b->volume();
    });

    for (box *p : v) {
        std::cout << "Volume = " << p->volume() << " | Sizes: ";
        p->print();
    }

    for (box *p : v) {
        delete p;
    }
    return 0;
}

```

### Задание 7 **(4)**

*Запишите класс* **contents** *с полями* **price** *и*
**fragility**. *Добавьте в класс инициализирующий конструктор и виртуальный метод* **delivery_price**. *Реализация
метода может быть произвольной, но при этом она должна разумно следовать из названия.*
*Добавьте метод* **addr**, *работающий как в предыдущих заданиях*.

* *Создайте класс* **package**, *унаследовав его от классов* **extbox** *и* **contents**.
  *Добавьте в класс инициализирующий конструктор.*
  *Переопределите метод* **delivery_price**, *чтобы учесть размеры коробки.*
  *Переопределите метод* **addr**, *чтобы он выводил все адреса полей посылки.*

* *Создайте объект класса* **package** *в куче и на стеке. Выведите адреса полей.
  Найдите размер объекта. Нарисуйте расположение полей объекта в памяти.*

* *Создайте три указателя типа* **box**, **extbox**, **contents** *и присвойте им
  указатель на созданный объект типа* **package**. *Выведите адреса, хранящиеся в указателях.*

* *Поясните, какие сложности могут возникнуть с реализацией множественного наследования в эффективном компилируемом языке, таком как С++*

*В отчет запишите выводы.*

Файл `contents.h`:

```
#pragma once
#include <iostream>

class contents {
protected:
    double price;
    bool fragility;
public:
    contents(double _price, bool _fragility)
        : price(_price), fragility(_fragility) {}

    virtual ~contents() {}

    virtual double delivery_price() {
        return fragility ? price * 0.2 : price * 0.1;
    }

    void addr() {
        std::cout << "contents object: " << this << std::endl;
        std::cout << "price:           " << &price << std::endl;
        std::cout << "fragility:       " << &fragility << std::endl;
    }
};

```

Файл `package.h`:

```
#pragma once
#include <iostream>
#include "extbox.h"
#include "contents.h"

class package : public extbox, public contents {
public:
    package(double _l, double _w, double _h, double _t, double _price, bool _fragility)
        : extbox(_l, _w, _h, _t), contents(_price, _fragility) {}

    double delivery_price() {
        return contents::delivery_price() + volume() * 0.5;
    }

    void addr() {
        std::cout << "package object: " << this << std::endl;
        extbox::addr();
        contents::addr();
    }
};

```

Файл `main.cpp`:

```
#include <iostream>
#include "package.h"

int main() {
    package p_stack(10, 6, 4, 1, 500, true);
    package *p_heap = new package(10, 6, 4, 1, 500, true);

    std::cout << "Sizeof package: " << sizeof(p_stack) << std::endl;
    std::cout << "Delivery price: " << p_stack.delivery_price() << std::endl;

    std::cout << "\n--- Stack package addresses ---" << std::endl;
    p_stack.addr();

    std::cout << "\n--- Heap package addresses ---" << std::endl;
    p_heap->addr();

    box *pb = p_heap;
    extbox *peb = p_heap;
    contents *pc = p_heap;

    std::cout << "\n--- Pointers ---" << std::endl;
    std::cout << "package*:  " << p_heap << std::endl;
    std::cout << "box*:      " << pb << std::endl;
    std::cout << "extbox*:   " << peb << std::endl;
    std::cout << "contents*: " << pc << std::endl;

    delete p_heap;
    return 0;
}

```

**Расположение полей объекта `package` в памяти (размер 64 байта):**
Поля суперклассов располагаются в памяти друг за другом в том порядке, в котором они указаны при наследовании (`extbox`, затем `contents`):

```
[ vptr_box (8) | length (8) | widht (8) | height (8) | thickness (8) | vptr_contents (8) | price (8) | fragility (1 + 7 выравнивание) ]
^                                                                    ^
адреса package*, box* и extbox* совпадают                            адрес contents* смещен на +40 байт

```

**Выводы и сложности множественного наследования в C++:**

1. Указатели `package*`, `box*` и `extbox*` хранят **один и тот же адрес** (начало объекта), а указатель `contents*` хранит **другой адрес**, смещенный на размер первой части объекта (`extbox`, 40 байт). При приведении типа `contents *pc = p_heap;` компилятор автоматически прибавляет это смещение к адресу.

2. **Сложности множественного наследования:**

   * **Сдвиг адресов указателей:** Нельзя просто поменять тип указателя без изменения его числового значения — компилятору приходится вычислять смещения и корректировать указатель `this` при вызове методов второго суперкласса.

   * **Конфликт одинаковых имен:** Если у двух суперклассов есть поля или методы с одинаковыми именами, возникает неоднозначность, и приходится явно указывать пространство имен через `::`.

   * **Проблема ромба:** Если два суперкласса сами унаследованы от одного общего предка, то поля этого общего предка дублируются в объекте дважды (решается только через виртуальное наследование с добавлением дополнительных указателей).

### Задание 8 **(3)**

*Напишите программу, в которой объявите вектор из указателей типа* **box**. *Создайте несколько объектов разных типов*
**box**, **extbox**, **package** *и занесите указатели на них в вектор.
Напишите программу, которая найдет количество объектов каждого из типов в векторе.*

*В отчет запишите пояснения к работе программы.*

Для определения реального типа объекта по указателю базового класса `box*` используем оператор `dynamic_cast` из лекции. Если преобразование допустимо, `dynamic_cast` возвращает ненулевой указатель, иначе — `nullptr`.

Так как `package` является наследником `extbox`, а `extbox` — наследником `box`, проверять типы нужно строго **от самого младшего наследника к самому старшему** (`package` -> `extbox` -> `box`), иначе объект `package` определится и как `extbox` тоже:

```
#include <iostream>
#include <vector>
#include "box.h"
#include "extbox.h"
#include "package.h"

int main() {
    std::vector<box*> v;
    v.push_back(new box(2, 3, 4));
    v.push_back(new extbox(10, 6, 4, 1));
    v.push_back(new package(10, 6, 4, 1, 500, true));
    v.push_back(new box(5, 5, 5));
    v.push_back(new package(8, 8, 8, 1, 1000, false));
    v.push_back(new extbox(6, 4, 2, 1));

    int count_box = 0;
    int count_extbox = 0;
    int count_package = 0;

    for (box *p : v) {
        if (dynamic_cast<package*>(p) != nullptr) {
            count_package++;
        } else if (dynamic_cast<extbox*>(p) != nullptr) {
            count_extbox++;
        } else {
            count_box++;
        }
    }

    std::cout << "box:     " << count_box << std::endl;
    std::cout << "extbox:  " << count_extbox << std::endl;
    std::cout << "package: " << count_package << std::endl;

    for (box *p : v) {
        delete p;
    }
    return 0;
}

```

**Пояснения к работе программы:**

1. Оператор `dynamic_cast` работает только с полиморфными классами (у которых есть хотя бы один виртуальный метод — у нас это `virtual double volume()` и `virtual ~box()` в классе `box`).

2. Используется конструкция `if ... else if ... else` от более конкретного подкласса к базовому:

   * Сначала проверяем `dynamic_cast<package*>(p)` — если объект действительно является посылкой `package`, срабатывает первая ветка.

   * Если это не `package`, проверяем `dynamic_cast<extbox*>(p)` — сработает только для обычных `extbox`.

   * Если оба приведения вернули `nullptr`, значит объект имеет базовый тип `box`.

3. На экран выводится точное количество объектов каждого типа: `box: 2`, `extbox: 2`, `package: 2`.