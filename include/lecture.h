//
// Created by user on 04.11.2025.
//

#ifndef LAB3_V1_LECTURE_H
#define LAB3_V1_LECTURE_H
#include<set>
#include<string>
#include"component.h"

namespace Lecture {
    /**
 * @class Lecture
 * @brief Класс, представляющий лекционный компонент учебного курса
 *
 * Класс является финальным (final) наследником абстрактного класса Component.
 * Содержит информацию о лекции: группы, аннотацию и формы контроля.
 */
    class Lecture final : public Components::Component {
    private:
        std::set<std::string> groups; ///< поток групп
        std::string annotation; ///< аннотация лекции
        std::set<Components::ControlForms> controlForm; ///< формы семестрового зачета
    public:
        /**
         * @brief Инициализирующий конструктор
         * @param hours ///< объём часов
         * @param groups ///< поток групп
         * @param annotation ///< аннотация курса
         */
        Lecture(int hours, const std::set<std::string>& groups, std::string annotation);

        /**
         * @brief getter потока групп
         * @return Константная ссылка на множество групп
         */
        [[nodiscard]] const std::set<std::string>& getGroups() const { return groups; }

        /**
        * @brief Установка нового множества групп для лекции
     * @param groups Новое множество групп
     * @throw std::invalid_argument Если множество групп пустое
     *
     * Заменяет текущее множество групп на новое и выполняет валидацию.
     */
        void setGroups(const std::set<std::string>& groups);

        /**
   * @brief Получение аннотации лекционного курса
   * @return Константная ссылка на строку с аннотацией
   */
        [[nodiscard]] const std::string& getAnnotation() const {return annotation;}

        /**
  * @brief Установка новой аннотации для лекционного курса
  * @param annotation Новая аннотация
  * @throw std::invalid_argument Если аннотация пустая
  *
  * Заменяет текущую аннотацию на новую и выполняет валидацию.
  */
        void setAnnotation(std::string annotation);

        /**
        * @brief Получение форм контроля по лекционному курсу
        * @return Константная ссылка на множество форм контроля
        */
        [[nodiscard]] const std::set<Components::ControlForms>& getControlForm() const {return controlForm;}
        /**
     * @brief Добавление новой формы контроля
     * @param form Форма контроля для добавления
     *
     * Добавляет указанную форму контроля во множество форм контроля курса.
     * Если форма уже присутствует, операция не имеет эффекта (множество игнорирует дубликаты).
     */
        void addControlForm(const Components::ControlForms& form);
        /**
  * @brief Удаление формы контроля
  * @param form Форма контроля для удаления
  *
  * Удаляет указанную форму контроля из множества форм контроля курса.
  * Если формы нет в множестве, операция не имеет эффекта.
  */
        void removeControlForm(const Components::ControlForms& form);
        /**
           * @brief Получение типа компонента
           * @return Строка "Lecture" - тип лекционного компонента
           * @override
           *
           * Реализация чисто виртуального метода из базового класса Component.
           */
        [[nodiscard]] std::string getType() const override { return "Lecture"; }
        /**
         * @brief Вывод полной информации о лекции
         * @override
         *
         * Выводит в стандартный поток вывода информацию о лекции:
         * тип, часы, группы, аннотацию и формы контроля.
         */
        void show() const override;

    protected:
        /**
   * @brief Валидация специфических параметров лекции
   * @override
   * @throw std::invalid_argument Если:
   *         - множество групп пустое
   *         - аннотация пустая
   *
   * Реализация чисто виртуального метода из базового класса Component.
   * Проверяет корректность данных, специфичных для лекции.
   */
        void validate() override;

    };
}
#endif //LAB3_V1_LECTURE_H