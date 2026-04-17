
    //
    // Created by user on 05.11.2025.
    //

#ifndef LAB3_V1_SEMINAR_H
#define LAB3_V1_SEMINAR_H

#include "component.h"
#include <vector>
#include <string>

    namespace Seminars{
        /**
 * @class Seminar
 * @brief Класс, представляющий семинарский компонент учебного курса
 *
 * Класс является наследником абстрактного класса Component.
 * Содержит информацию о семинаре: дату начала и формы промежуточного контроля.
 */
        class Seminar : public Components::Component {
        private:
            Components::Date start_date;
            std::vector<Components::ControlForms> middle_controlForm;
        public:
            /**
 * @brief Конструктор класса Seminar
 * @param hours Количество учебных часов, выделенных на семинары
 * @param d День начала семинаров
 * @param m Месяц начала семинаров
 * @param y Год начала семинаров
 * @param controlForm Вектор форм промежуточного контроля (по умолчанию пустой)
 * @throw std::invalid_argument Если параметры некорректны (см. validate())
 *
 * Создает объект Seminar с указанными параметрами и выполняет валидацию.
 * Дата должна быть корректной согласно валидации в классе Date.
 */
            Seminar(int hours, int d, int m, int y, const std::vector<Components::ControlForms>& controlForm = {});
            /**
             * @brief Получение даты начала семинаров
             * @return Константная ссылка на объект Date
             */
            [[nodiscard]] const Components::Date& getStartDate() const { return start_date; }
            /**
 * @brief Установка новой даты начала семинаров
 * @param date Новая дата начала
 * @throw std::invalid_argument Если дата некорректна
 *
 * Заменяет текущую дату начала семинаров на новую.
 * Дата валидируется конструктором класса Date.
 */
            void setStartDate(const Components::Date& date);
            /**
             * @brief Получение форм промежуточного контроля на семинарах
             * @return Константная ссылка на вектор форм контроля
             */
            [[nodiscard]] const std::vector<Components::ControlForms>& getMiddleControlForm() const { return middle_controlForm; }
            /**
 * @brief Добавление формы промежуточного контроля
 * @param control Форма контроля для добавления
 *
 * Добавляет указанную форму контроля в конец вектора форм контроля.
 * Вектор может содержать дубликаты форм контроля.
 */
            void addMiddleControl(const Components::ControlForms& control);
            /**
 * @brief Удаление формы промежуточного контроля
 * @param control Форма контроля для удаления
 *
 * Удаляет первое вхождение указанной формы контроля из вектора.
 * Если форма не найдена, операция не имеет эффекта.
 */
            void delMiddleControl(const Components::ControlForms& control);
            /**
             * @brief Получение типа компонента
             * @return Строка "Seminar" - тип семинарского компонента
             * @override
             *
             * Реализация чисто виртуального метода из базового класса Component.
             */
            [[nodiscard]] std::string getType() const override { return "Seminar";}
            /**
             * @brief Вывод полной информации о семинаре
             * @override
             *
             * Выводит в стандартный поток вывода информацию о семинаре:
             * тип, часы, дату начала и формы промежуточного контроля.
             */
            void show() const override;
        protected:
            /**
 * @brief Валидация специфических параметров семинара
 * @override
 * @throw std::invalid_argument Если:
 *         - количество часов не соответствует ожидаемому для семинаров
 *         - дата начала находится в недопустимом временном диапазоне
 *
 * Реализация чисто виртуального метода из базового класса Component.
 * Проверяет корректность данных, специфичных для семинара.
 */
            void validate() override;

        };
    }
#endif //LAB3_V1_SEMINAR_H
