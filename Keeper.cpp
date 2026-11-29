#include "Keeper.h"

#include "Diagnostics.h"
#include "Drum.h"
#include "Exceptions.h"
#include "StringInstrument.h"
#include "Wind.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <ostream>
#include <string>

Keeper::Keeper()
    : items_(nullptr), size_(0), capacity_(0) {
    logLifecycle("Keeper", "вызван конструктор без параметров");
}

Keeper::Keeper(const Keeper& other)
    : items_(nullptr), size_(0), capacity_(0) {
    if (other.size_ > 0) {
        items_ = new Base*[other.size_];
        capacity_ = other.size_;

        try {
            for (std::size_t i = 0; i < other.size_; ++i) {
                items_[i] = other.items_[i]->clone();
                ++size_;
            }
        } catch (...) {
            clear();
            throw;
        }
    }
    logLifecycle("Keeper", "вызван конструктор копирования");
}

Keeper::~Keeper() {
    clear();
    logLifecycle("Keeper", "вызван деструктор");
}

Keeper& Keeper::operator=(const Keeper& other) {
    if (this != &other) {
        Keeper copy(other);
        swap(copy);
    }
    std::cout << "Выполнено глубокое копирование Keeper.\n";
    return *this;
}

void Keeper::reserve(std::size_t newCapacity) {
    if (newCapacity <= capacity_) {
        return;
    }

    Base** newItems = new Base*[newCapacity];
    for (std::size_t i = 0; i < size_; ++i) {
        newItems[i] = items_[i];
    }

    delete[] items_;
    items_ = newItems;
    capacity_ = newCapacity;
}

void Keeper::clear() noexcept {
    for (std::size_t i = 0; i < size_; ++i) {
        delete items_[i];
    }
    delete[] items_;
    items_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}

void Keeper::swap(Keeper& other) noexcept {
    Base** tempItems = items_;
    items_ = other.items_;
    other.items_ = tempItems;

    const std::size_t tempSize = size_;
    size_ = other.size_;
    other.size_ = tempSize;

    const std::size_t tempCapacity = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = tempCapacity;
}

std::size_t Keeper::getSize() const {
    return size_;
}

bool Keeper::empty() const {
    return size_ == 0;
}

void Keeper::add(const Base& instrument) {
    Base* copy = instrument.clone();
    try {
        addOwned(copy);
    } catch (...) {
        delete copy;
        throw;
    }
}

void Keeper::addOwned(Base* instrument) {
    if (instrument == nullptr) {
        throw ValidationException("Нельзя добавить пустой указатель вместо инструмента.");
    }

    if (size_ == std::numeric_limits<std::size_t>::max()) {
        throw std::length_error("Достигнут максимальный размер контейнера Keeper.");
    }

    if (size_ == capacity_) {
        const std::size_t newCapacity = (capacity_ == 0) ? 2 : capacity_ * 2;
        if (newCapacity < capacity_) {
            throw std::length_error("Переполнение размера динамического массива Keeper.");
        }
        reserve(newCapacity);
    }

    items_[size_] = instrument;
    ++size_;
    std::cout << "Keeper Объект категории \"" << instrument->getKind()
              << "\" добавлен. Всего объектов: " << size_ << ".\n";
}

void Keeper::remove(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Невозможно удалить инструмент: указанного номера нет в Keeper");
    }

    delete items_[index];
    for (std::size_t i = index; i + 1 < size_; ++i) {
        items_[i] = items_[i + 1];
    }
    --size_;
    items_[size_] = nullptr;

    std::cout << "[Keeper] Объект удалён. Осталось объектов: " << size_ << ".\n";
}

Base& Keeper::at(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Номер инструмента выходит за границы Keeper");
    }
    return *items_[index];
}

const Base& Keeper::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Номер инструмента выходит за границы Keeper");
    }
    return *items_[index];
}

Base& Keeper::operator[](std::size_t index) {
    return at(index);
}

const Base& Keeper::operator[](std::size_t index) const {
    return at(index);
}

void Keeper::print(std::ostream& out) const {
    if (empty()) {
        out << "Keeper пуст: в оркестре пока нет зарегистрированных инструментов\n";
        return;
    }

    out << "\nСПИСОК ИНСТРУМЕНТОВ ОРКЕСТРА" << '\n';
    for (std::size_t i = 0; i < size_; ++i) {
        out << "\nИнструмент №" << (i + 1) << '\n';
        out << *items_[i];
    }
    out << "\nВсего объектов: " << size_ << '\n';
}

void Keeper::saveToFile(const std::string& filename) const {
    std::ofstream out(filename, std::ios::out | std::ios::trunc);
    if (!out.is_open()) {
        throw FileException("Не удалось открыть файл для сохранения: " + filename);
    }

    out << size_ << '\n';
    for (std::size_t i = 0; i < size_; ++i) {
        items_[i]->save(out);
    }

    out.flush();
    if (!out.good()) {
        throw FileException("Ошибка при записи данных в файл: " + filename);
    }

    std::cout << "Keeper Сохранено объектов: " << size_
              << ". Файл: " << filename << '\n';
}

void Keeper::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw FileException("Не удалось открыть файл для загрузки: " + filename);
    }

    std::size_t count = 0;
    if (!(in >> count)) {
        throw FileException("Файл не содержит корректное количество объектов");
    }

    Keeper loaded;
    for (std::size_t i = 0; i < count; ++i) {
        std::string type;
        if (!(in >> type)) {
            throw FileException("Файл закончился при чтении объекта №" + std::to_string(i + 1) + ".");
        }

        Base* instrument = nullptr;
        if (type == "DRUM") {
            instrument = Drum::loadFromStream(in);
        } else if (type == "STRING") {
            instrument = StringInstrument::loadFromStream(in);
        } else if (type == "WIND") {
            instrument = Wind::loadFromStream(in);
        } else {
            throw FileException("В файле обнаружен неизвестный тип инструмента: " + type);
        }

        try {
            loaded.addOwned(instrument);
        } catch (...) {
            delete instrument;
            throw;
        }
    }

    in >> std::ws;
    if (!in.eof()) {
        throw FileException("После последней записи в файле обнаружены лишние данные");
    }

    swap(loaded);
    std::cout << "[Keeper] Восстановление завершено. Загружено объектов: "
              << size_ << ". Старое содержимое контейнера заменено.\n";
}

std::ostream& operator<<(std::ostream& out, const Keeper& keeper) {
    keeper.print(out);
    return out;
}
