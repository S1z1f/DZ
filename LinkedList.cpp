#include "LinkedList.h" // Подключаем заголовочный файл с объявлением класса LinkedList
#include <iostream>     
#include <fstream>      // Для работы с файловыми потоками (ifstream, ofstream)
#include <sstream>      // Для разбора строки из файла по запятым (stringstream)
#include <stdexcept>    // Для генерации исключений при ошибках парсинга чисел

using namespace std;

// Конструктор: инициализирует пустой список (указатели обнуляются, задаётся тип, счётчик = 0)
LinkedList::LinkedList(int listType) : head(nullptr), tail(nullptr), type(listType), count(0) {}

// Деструктор: автоматически вызывается при уничтожении объекта и освобождает всю выделенную память
LinkedList::~LinkedList() {
    clear();
}

// Вспомогательный метод: возвращает true, если список двунаправленный (тип 2 или 4)
bool LinkedList::isDoubly() const {
    return type == 2 || type == 4;
}

// Вспомогательный метод: возвращает true, если список кольцевой (тип 3 или 4)
bool LinkedList::isCircular() const {
    return type == 3 || type == 4;
}

// Восстанавливает правильные связи между головой (head) и хвостом (tail) после любых изменений списка
void LinkedList::fixLinks() {
    if (!head) { // Если список стал пустым, обнуляем и указатель на хвост
        tail = nullptr;
        return;
    }
    if (isCircular()) {
        tail->next = head; // В кольцевом списке хвост всегда ссылается на голову
        if (isDoubly()) {
            head->prev = tail; // В двунаправленном кольцевом голова ссылается назад на хвост
        }
    } else {
        tail->next = nullptr; // В некольцевом списке за хвостом ничего нет
        if (isDoubly()) {
            head->prev = nullptr; // В некольцевом двунаправленном перед головой ничего нет
        }
    }
}

// Проверка, пуст ли список
bool LinkedList::isEmpty() const {
    return count == 0;
}

// Геттер: возвращает текущий тип списка (1..4 или 0, если список удалён)
int LinkedList::getType() const {
    return type;
}

// Сеттер: устанавливает новый тип списка
void LinkedList::setType(int newType) {
    type = newType;
}

// Добавление нового элемента в конец списка
void LinkedList::add(int val) {
    Node* newNode = new Node(val); // Выделяем динамическую память под новый узел
    if (!head) {
        // Если список был пуст, новый узел становится одновременно и головой, и хвостом
        head = tail = newNode;
    } else {
        tail->next = newNode; // Присоединяем новый узел после текущего хвоста
        if (isDoubly()) {
            newNode->prev = tail; // Если список двунаправленный, связываем новый узел с предыдущим хвостом
        }
        tail = newNode; // Обновляем указатель на хвост
    }
    count++;     // Увеличиваем счётчик элементов
    fixLinks();  // Корректируем замыкание (если список кольцевой)
}

// Вывод всех элементов списка в консоль с визуализацией связей
void LinkedList::print() const {
    if (isEmpty()) {
        cout << "Список пуст." << endl;
        return;
    }

    // Выбираем разделитель в зависимости от направленности списка
    string sep = isDoubly() ? " <-> " : " -> ";
    Node* curr = head; // Начинаем обход с головы списка

    // Проходим ровно count раз (это защищает от бесконечного цикла в кольцевых списках)
    for (int i = 0; i < count; ++i) {
        cout << curr->data;
        if (i < count - 1) {
            cout << sep; // Ставим стрелку между элементами
        }
        curr = curr->next; // Переходим к следующему узлу
    }

    // Для кольцевых списков визуально показываем, что хвост замкнут на начало
    if (isCircular()) {
        cout << sep << "(замкнут на начало: " << head->data << ")";
    }
    cout << endl;
}

// Поиск всех позиций искомого значения (нумерация позиций начинается с 1)
vector<int> LinkedList::find(int val) const {
    vector<int> positions; // Вектор для хранения найденных позиций
    if (isEmpty()) return positions;

    Node* curr = head;
    for (int i = 0; i < count; ++i) {
        if (curr->data == val) {
            positions.push_back(i + 1); // Записываем позицию (i + 1)
        }
        curr = curr->next;
    }
    return positions; // Возвращаем список всех позиций (пустой, если ничего не найдено)
}

// Удаление первого вхождения (removeAll == false) или всех вхождений (removeAll == true)
bool LinkedList::remove(int val, bool removeAll) {
    if (isEmpty()) return false;

    bool removed = false;       // Флаг, был ли удалён хотя бы один элемент
    Node* curr = head;          // Текущий проверяемый узел
    Node* prevNode = tail;      // Предыдущий узел (перед head логически стоит tail)
    int initialCount = count;   // Запоминаем исходное число элементов для безопасного прохода

    for (int i = 0; i < initialCount; ++i) {
        Node* nextNode = curr->next; // Заранее сохраняем указатель на следующий узел до удаления curr

        if (curr->data == val) {
            // Особый случай: удаляется единственный элемент в списке
            if (count == 1) {
                delete curr;
                head = tail = nullptr;
                count = 0;
                return true;
            }

            // Если удаляем голову или хвост, сдвигаем соответствующие указатели
            if (curr == head) {
                head = nextNode;
            }
            if (curr == tail) {
                tail = prevNode;
            }

            // Перекидываем связь в обход удаляемого узла
            prevNode->next = nextNode;
            if (isDoubly()) {
                nextNode->prev = prevNode;
            }

            delete curr;      // Освобождаем память удалённого узла
            count--;          // Уменьшаем счётчик элементов
            removed = true;   // Отмечаем успешное удаление
            fixLinks();       // Восстанавливаем граничные связи

            // Если требовалось удалить только первое вхождение — сразу выходим
            if (!removeAll) {
                return true;
            }
        } else {
            // Если узел не удалялся, сдвигаем указатель предыдущего узла на текущий
            prevNode = curr;
        }
        curr = nextNode; // Переходим к следующему узлу
    }
    return removed;
}

// Полная очистка списка и освобождение динамической памяти
void LinkedList::clear() {
    if (isEmpty()) return;

    Node* curr = head;
    for (int i = 0; i < count; ++i) {
        Node* nextNode = curr->next; // Сохраняем адрес следующего узла перед удалением текущего
        delete curr;                 // Освобождаем память
        curr = nextNode;
    }
    head = tail = nullptr; // Обнуляем указатели
    count = 0;             // Сбрасываем счётчик
}

// Запись типа списка и его элементов в текстовый файл
bool LinkedList::saveToFile(const string& filename) const {
    if (isEmpty()) {
        cout << "Ошибка: нельзя записать пустой список в файл." << endl;
        return false;
    }

    ofstream out(filename); // Открываем файл на запись
    if (!out.is_open()) {
        cout << "Ошибка: не удалось открыть файл для записи." << endl;
        return false;
    }

    // Определяем символьный маркер типа согласно условию задания
    string typeMarker;
    switch (type) {
        case 1: typeMarker = ">"; break;
        case 2: typeMarker = "<>"; break;
        case 3: typeMarker = ">0"; break;
        case 4: typeMarker = "<>0"; break;
        default: return false;
    }

    out << typeMarker << endl; // Первой строкой записываем маркер типа
    Node* curr = head;
    // Второй строкой записываем все элементы через запятую
    for (int i = 0; i < count; ++i) {
        out << curr->data;
        if (i < count - 1) out << ",";
        curr = curr->next;
    }
    out << endl;
    out.close(); // Закрываем файл
    return true;
}

// Чтение типа списка и элементов из текстового файла
bool LinkedList::loadFromFile(const string& filename) {
    // По условию: если в программе уже есть список, загрузка запрещена
    if (!isEmpty()) {
        cout << "Ошибка: в программе уже существует связный список! Удалите его перед загрузкой из файла." << endl;
        return false;
    }

    ifstream in(filename); // Открываем файл на чтение
    if (!in.is_open()) {
        cout << "Ошибка: не удалось открыть файл для чтения." << endl;
        return false;
    }

    // Считываем первую строку — маркер типа списка
    string typeMarker;
    if (!getline(in, typeMarker)) {
        cout << "Ошибка: файл пуст или повреждён." << endl;
        return false;
    }

    // Удаляем символ возврата каретки '\r', если файл был создан в Windows (CRLF)
    if (!typeMarker.empty() && typeMarker.back() == '\r') {
        typeMarker.pop_back();
    }

    // Переводим символьный маркер в числовой код типа (1..4)
    int parsedType = 0;
    if (typeMarker == ">") parsedType = 1;
    else if (typeMarker == "<>") parsedType = 2;
    else if (typeMarker == ">0") parsedType = 3;
    else if (typeMarker == "<>0") parsedType = 4;
    else {
        cout << "Ошибка: неизвестный маркер типа списка в файле (" << typeMarker << ")." << endl;
        return false;
    }

    // Считываем вторую строку — элементы списка через запятую
    string elementsLine;
    if (!getline(in, elementsLine)) {
        cout << "Ошибка: отсутствуют элементы списка в файле." << endl;
        return false;
    }

    if (!elementsLine.empty() && elementsLine.back() == '\r') {
        elementsLine.pop_back();
    }

    // Разбираем строку на целые числа во временный вектор (чтобы при ошибке не испортить состояние объекта)
    vector<int> values;
    stringstream ss(elementsLine);
    string item;
    while (getline(ss, item, ',')) {
        try {
            size_t pos = 0;
            int val = stoi(item, &pos);
            if (pos != item.length()) throw invalid_argument("extra chars");
            values.push_back(val);
        } catch (...) {
            cout << "Ошибка: некорректное значение элемента в файле." << endl;
            return false;
        }
    }

    if (values.empty()) {
        cout << "Ошибка: список элементов в файле пуст." << endl;
        return false;
    }
    // Если файл полностью валиден, устанавливаем тип и добавляем все считанные элементы
    setType(parsedType);
    for (int v : values) {
        add(v);
    }

    in.close(); // Закрываем файл
    return true;
}
