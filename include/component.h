
#ifndef LAB3_V1_COMPONENT_H
#define LAB3_V1_COMPONENT_H
#include <stdexcept>
#include<iostream>
#include <format>
/**
 * @enum ControlForms
 * @brief Перечисление форм контроля знаний
 *
 * Определяет возможные формы контроля учебных компонентов.
 */
namespace Components {
    enum struct ControlForms{
        EXAM,
        KR,
        ZACHET,
        DZ
    };
    /**
     * @struct Date
     * @brief Структура для представления даты с валидацией
     *
     * Предоставляет функциональность для работы с датами в диапазоне 2000-2100 годов
     * с автоматической проверкой корректности.
     */
    struct Date {
        int day;
        int month;
        int year;
        /**
         * @brief Конструктор структуры Date
         * @param d День
         * @param m Месяц
         * @param y Год
         * @throw std::invalid_argument Если дата некорректна
         *
         * Создает объект Date и автоматически проверяет корректность даты.
         */
        Date(int d, int m, int y) : day(d), month(m), year(y) {
            validate();
        }

    private:
        /**
 * @brief Проверка корректности даты
 * @throw std::invalid_argument Если дата некорректна
 *
 * Проверяет:
 * - Год в диапазоне 2000-2100
 * - Месяц в диапазоне 1-12
 * - День в соответствии с месяцем и високосным годом
 */
        void validate() const {
            if (year < 2000 || year > 2100) {
                throw std::invalid_argument(std::format("Invalid year: {}", year));
            }
            if (month < 1 || month > 12) {
                throw std::invalid_argument(std::format("Invalid month: {}", month));
            }

            static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
            int maxDays = daysInMonth[month - 1];

            if (month == 2 && isLeapYear(year)) {
                maxDays = 29;
            }

            if (day < 1 || day > maxDays) {
                throw std::invalid_argument(std::format("Invalid day: {} for month {}", day, month));
            }
        }

        /**
         * @brief Проверка, является ли год високосным
         * @param y Год для проверки
         * @return true если год високосный, false в противном случае
         */
        static bool isLeapYear(int y) {
            return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        }

    public:
        /**
  * @brief Вывод даты в стандартный поток вывода
  *
  * Формат вывода: день/месяц/год
  */
        void print() const {
            std::cout << day << "/" << month << "/" << year;
        }
        /**
          * @brief Преобразование даты в строку
          * @return Строковое представление даты в формате "дд/мм/гггг"
          */
        [[nodiscard]] std::string toString() const {
            return std::format("{:02d}/{:02d}/{}", day, month, year);
        }
    };
    /**
     * @class Component
     * @brief Абстрактный базовый класс для учебных компонентов
     *
     * Определяет общий интерфейс и базовую функциональность для всех типов
     * учебных компонентов. Класс является абстрактным и требует реализации
     * виртуальных методов в производных классах.
     */
    class Component {
    private:
        /**
 * @brief Базовая валидация общих параметров
 * @throw std::invalid_argument Если количество часов отрицательное
 */
        void validateBase() const {
            if (hours<0) throw std::invalid_argument("hours<0");
        }
    protected:
        int hours;
        /**
 * @brief Виртуальный метод для специфической валидации производных классов
 * @pure
 *
 * Должен быть реализован в производных классах для проверки
 * специфических условий валидности.
 */
        virtual void validate() = 0;
    public:
        /**
   * @brief Конструктор базового класса Component
   * @param hours Количество учебных часов
   * @throw std::invalid_argument Если hours < 0
   */
        explicit Component(const int hours) : hours(hours) {
            validateBase();
        }

        /**
         * @brief Виртуальный деструктор
         */
        virtual ~Component() = default;
        /**
 * @brief Получение типа компонента
 * @return Строка с названием типа компонента
 * @pure
 */
        [[nodiscard]] virtual std::string getType() const = 0;
        /**
   * @brief Получение количества учебных часов
   * @return Количество часов
   */
        [[nodiscard]] int getHours() const {return hours;}
        /**
  * @brief Установка количества учебных часов
  * @param hours Новое количество часов
  */
        void setHours(int hours);
        /**
 * @brief Вывод информации о компоненте
 * @pure
 *
 * Должен быть реализован в производных классах для вывода
 * полной информации о компоненте.
 */
        virtual void show() const = 0;

    };
    /**
 * @brief Преобразование перечисления ControlForms в строку
 * @param form Форма контроля
 * @return Строковое представление формы контроля
 * @throw std::invalid_argument Если передано неизвестное значение
 */
    std::string ControlFormToString(const ControlForms& form) ;
}
#endif //LAB3_V1_COMPONENT_H