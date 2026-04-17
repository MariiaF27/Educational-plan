//
// Created by user on 02.12.2025.
//

#ifndef EDUCATIONAL_SYSTEM_VECTOR_H
#define EDUCATIONAL_SYSTEM_VECTOR_H

#include <stdexcept>

namespace MyContainers {
    template<typename T>

    class vector {
    private:
        T* data_;
        size_t capacity_;
        size_t size_;
    public:
        /**
 * @brief Конструктор по умолчанию
 * @post Создает пустой вектор с нулевой емкостью и размером
 */
        vector () : data_(nullptr), capacity_(0), size_(0) {}
        /**
 * @brief Конструктор с заданной начальной емкостью
 * @param initial_capacity Начальная емкость вектора
 * @post Создает вектор заданной емкости, все элементы инициализируются значением T()
 * @throw std::bad_alloc Если не удалось выделить память
 */
        explicit vector(size_t initial_capacity)
            : data_(new T[initial_capacity]), capacity_(initial_capacity), size_(initial_capacity) {
            for (size_t i = 0; i < initial_capacity; ++i) {
                data_[i] = T();  // Или nullptr для указателей
            }
        }
        /**
 * @brief Деструктор
 * @post Освобождает всю выделенную память
 */
        ~vector() {
            delete[] data_;
        }

        vector(const vector& ) = delete;
        vector& operator=(const vector&) = delete;
        /**
         * @brief Конструктор перемещения
         * @param other Вектор, из которого происходит перемещение
         * @post other становится пустым (нулевые указатели и размеры)
         */
        vector(vector&& other) noexcept : data_(other.data_), capacity_(other.capacity_), size_(other.size_) {
            other.data_ = nullptr;
            other.capacity_ = 0;
            other.size_ = 0;
        }
        /**
         * @brief Оператор присваивания перемещением
         * @param other Вектор, из которого происходит перемещение
         * @return Ссылка на текущий объект
         * @post Текущий объект получает данные other, other становится пустым
         */
        vector& operator=(vector&& other) noexcept{
            std::swap(data_, other.data_);
            std::swap(capacity_, other.capacity_);
            std::swap(size_, other.size_);
            return *this;
        }
        /**
         * @brief Оператор доступа к элементу по индексу
         * @param index Индекс элемента (0-based)
         * @return Ссылка на элемент
         * @throw std::out_of_range Если index >= size()
         */
        T& operator[](size_t index) {
            if (index>=size_) throw std::out_of_range("Index out of range");
            return data_[index];
        }
        /**
         * @brief Константный оператор доступа к элементу по индексу
         * @param index Индекс элемента (0-based)
         * @return Константная ссылка на элемент
         * @throw std::out_of_range Если index >= size()
         */
        const T& operator[](size_t index) const {
            if (index>=size_) throw std::out_of_range("Index out of range");
            return data_[index];
        }
        /**
         * @brief Доступ к последнему элементу
         * @return Ссылка на последний элемент
         * @throw std::out_of_range Если вектор пуст
         */

        T& back() {
            if (size_ == 0) throw std::out_of_range("Vector is empty");
            return data_[size_ - 1];
        }
        /**
           * @brief Константный доступ к последнему элементу
           * @return Константная ссылка на последний элемент
           * @throw std::out_of_range Если вектор пуст
           */
        const T& back() const {
            if (size_ == 0) throw std::out_of_range("Vector is empty");
            return data_[size_ - 1];
        }
        /**
         * @brief Получить текущий размер вектора
         * @return Количество элементов в векторе
         */
        [[nodiscard]] size_t size() const { return size_;}
        /**
         * @brief Получить текущую емкость вектора
         * @return Количество элементов, под которые выделена память
         */
        [[nodiscard]] size_t capacity() const { return capacity_;}
        /**
          * @brief Проверить, пуст ли вектор
          * @return true если вектор пуст, false в противном случае
          */
        [[nodiscard]] bool empty() const { return size_ == 0;}

        /**
  * @brief Получить указатель на данные
  * @return Указатель на начало массива данных
  */
        T* data() { return data_; }

        /**
         * @brief Получить константный указатель на данные
         * @return Константный указатель на начало массива данных
         */
        const T* data() const { return data_; }

        /**
         * @brief Получить итератор на начало
         * @return Указатель на первый элемент
         */
        T* begin() { return data_; }

        /**
         * @brief Получить итератор на конец
         * @return Указатель на элемент, следующий за последним
         */
        T* end() { return data_ + size_; }

        /**
         * @brief Получить константный итератор на конец
         * @return Константный указатель на элемент, следующий за последним
         */
        const T* end() const { return data_ + size_; }
        void pop_back() {
            if (size_ == 0) throw std::out_of_range("Vector is empty");
            --size_;
        }
        /**
             * @brief Добавить элемент в конец (копирование)
             * @param val Элемент для добавления
             * @post Если size() == capacity(), емкость увеличивается (обычно в 2 раза)
             */
        void push_back(const T& val) {
            if (size_ >= capacity_) {
                reserve(capacity_ == 0 ? 16 : capacity_ * 2);
            }
            data_[size_] = val;
            ++size_;
        }
        /**
          * @brief Удалить последний элемент
          * @throw std::out_of_range Если вектор пуст
          * @post Размер уменьшается на 1, деструктор элемента не вызывается
          */
        void push_back(T&& val) {
            if (size_ >= capacity_) {
                reserve(capacity_ == 0 ? 16 : capacity_ * 2);
            }
            data_[size_] = std::move(val);
            ++size_;
        }

        /**
          * @brief Резервирование памяти
          * @param new_capacity Новая емкость (должна быть >= текущей capacity())
          * @post Если new_capacity > capacity(), выделяется новая память, старые данные перемещаются
          * @note Не изменяет size(), только capacity()
          */

        void reserve(size_t new_capacity) {
            if (new_capacity > capacity_) {
                T* new_data = new T[new_capacity];  // ← new T[]

                for (size_t i = 0; i < size_; ++i) {
                    new_data[i] = std::move(data_[i]);
                }

                delete[] data_;  // ← delete[]
                data_ = new_data;
                capacity_ = new_capacity;
            }
        }
        /**
         * @brief Изменить размер вектора
         * @param new_size Новый размер
         * @param value Значение для инициализации новых элементов (по умолчанию T())
         * @post Если new_size > size(), новые элементы инициализируются value
         *       Если new_size < size(), лишние элементы удаляются (вызывается деструктор)
         */
        void resize(size_t new_size, const T& value = T()) {
            if (new_size > capacity_) {
                // Нужно увеличить capacity (обычно в 2 раза или до new_size)
                size_t new_capacity = capacity_ == 0 ? new_size : capacity_ * 2;
                if (new_capacity < new_size) {
                    new_capacity = new_size;
                }
                reserve(new_capacity);
            }

            if (new_size > size_) {
                // Добавляем новые элементы со значением value
                for (size_t i = size_; i < new_size; ++i) {
                    new (data_ + i) T(value);  // placement new
                }
            } else if (new_size < size_) {
                // Уничтожаем лишние элементы
                for (size_t i = new_size; i < size_; ++i) {
                    (data_ + i)->~T();  // явный вызов деструктора
                }
            }

            size_ = new_size;
        }
        /**
         * @brief Очистить вектор
         * @post size() становится равным 0, capacity() не изменяется
         * @note Деструкторы элементов не вызываются
         */
        void clear() {
            size_ = 0;
        }

    };
}
#endif //EDUCATIONAL_SYSTEM_VECTOR_H