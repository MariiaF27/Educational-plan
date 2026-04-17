//
// Created by user on 05.11.2025.
//

#ifndef LAB3_V1_LABS_H
#define LAB3_V1_LABS_H
#include "component.h"
#include<vector>
#include<string>
namespace Labki {
    /**
 * @class LabsDescription
 * @brief Класс для описания отдельной лабораторной работы
 *
 * Содержит информацию об отдельной лабораторной работе:
 * индекс (номер) работы и ее трудоемкость (в часах или баллах).
 */
    class LabsDescription {
        std::string indexLab;
        int capacity;
    public:
        /**
   * @brief Конструктор по умолчанию
   *
   * Создает объект LabsDescription с пустым индексом и нулевой трудоемкостью.
   */
        LabsDescription();
        /**
     * @brief Параметризированный конструктор
     * @param indexLab Индекс (номер) лабораторной работы
     * @param capacity Трудоемкость лабораторной работы
     * @throw std::invalid_argument Если capacity отрицательна
     */
        LabsDescription(std::string indexLab, int capacity);
        /**
             * @brief Получение индекса лабораторной работы
             * @return Константная ссылка на строку с индексом работы
             */
        [[nodiscard]] const std::string& getIndexLab() const { return indexLab; }
        /**
    * @brief Получение трудоемкости лабораторной работы
    * @return Трудоемкость работы (в часах или баллах)
    */
        [[nodiscard]] int getCapacity() const { return capacity; }
        /**
   * @brief Установка нового индекса лабораторной работы
   * @param in Новый индекс лабораторной работы
   */
        void setIndexLab(std::string in);
        /**
     * @brief Установка новой трудоемкости лабораторной работы
     * @param cap Новая трудоемкость работы
     * @throw std::invalid_argument Если cap отрицательна
     */
        void setCapacity(int cap);
    };
    /**
 * @class Labs
 * @brief Класс, представляющий блок лабораторных работ в учебном курсе
 *
 * Класс является финальным (final) наследником абстрактного класса Component.
 * Управляет коллекцией лабораторных работ (LabsDescription) и содержит
 * информацию о дате начала, продолжительности и количестве лабораторных работ.
 */
    class Labs final : public Components::Component {
    private:
        int duration;
        Components::Date startDate;
        int countLabs_;
        std::vector<LabsDescription> labs;
    public:
        /**
 * @brief Конструктор класса Labs
 * @param hours Общее количество учебных часов на лабораторные работы
 * @param duration Продолжительность выполнения работ (в неделях)
 * @param d День начала лабораторных работ
 * @param m Месяц начала лабораторных работ
 * @param y Год начала лабораторных работ
 * @param labs_descriptions Вектор описаний лабораторных работ
 * @throw std::invalid_argument Если параметры некорректны (см. validate())
 */
        Labs(int hours, int duration, int d, int m, int y, const std::vector<LabsDescription>& labs_descriptions);
        /**
             * @brief Получение даты начала лабораторных работ
             * @return Константная ссылка на объект Date
             */
        [[nodiscard]] const Components::Date& getStartDate() const { return startDate; }
        /**
    * @brief Установка новой даты начала лабораторных работ
    * @param d Новая дата начала
    * @throw std::invalid_argument Если дата некорректна
    *
    * Устанавливает новую дату начала и выполняет валидацию.
    */
        void setStartDate(const Components::Date& d) {
            startDate = d;
            validate();
        }
        /**
            * @brief Получение продолжительности лабораторных работ
            * @return Продолжительность выполнения работ (в неделях)
            */
        [[nodiscard]] int getDuration() const { return duration; }
        /**
   * @brief Установка новой продолжительности лабораторных работ
   * @param d Новая продолжительность (в неделях)
   * @throw std::invalid_argument Если продолжительность отрицательна
   *
   * Устанавливает новую продолжительность и выполняет валидацию.
   */
        void setDuration(const int d) {
            if (d < 0) throw std::invalid_argument("duration must be greater than zero");
            duration = d;
            validate();
        }
        /**
    * @brief Получение количества лабораторных работ в семестре
    * @return Количество лабораторных работ (1 или 2)
    */
        [[nodiscard]] int getCountLabs() const { return countLabs_; }
        /**
   * @brief Установка количества лабораторных работ в семестре
   * @param countLabs Новое количество лабораторных работ
   * @throw std::invalid_argument Если countLabs не в диапазоне 1-2
   *
   * Устанавливает новое количество работ и выполняет валидацию.
   */
        void setCountLabs(int countLabs){
            if (countLabs<1 || countLabs>2) throw std::invalid_argument("countLabs must be between 1 and 2");
            countLabs_ = countLabs;
            validate();
        }
        /**
           * @brief Ввод описаний лабораторных работ с клавиатуры
           *
           * Запрашивает у пользователя ввод описаний лабораторных работ
           * через стандартный поток ввода.
           */
        void inputLabsDescription();

        /**
         * @brief Вывод описаний лабораторных работ
         *
         * Выводит в стандартный поток вывода все описания лабораторных работ.
         */
        void showLabsDescription() const;
        /**
     * @brief Получение всех описаний лабораторных работ
     * @return Константная ссылка на вектор описаний лабораторных работ
     */

        [[nodiscard]] const std::vector<LabsDescription>& getLabsDescription() const{ return labs;}
        /**
  * @brief Добавление нового описания лабораторной работы
  * @param desc Описание добавляемой лабораторной работы
  */
        void addLabsDescription(const LabsDescription& desc);
        /**
  * @brief Получение типа компонента
  * @return Строка "Labs" - тип лабораторного компонента
  * @override
  */

        [[nodiscard]] std::string getType() const override{ return "Labs"; }
        /**
 * @brief Вывод полной информации о лабораторных работах
 * @override
 *
 * Выводит в стандартный поток вывода информацию о блоке лабораторных работ:
 * тип, часы, дату начала, продолжительность, количество работ и их описания.
 */
        void show() const override;
        /**
 * @brief Получение всех лабораторных работ
 * @return Константная ссылка на вектор лабораторных работ
 *
 * Синоним для getLabsDescription().
 */
        [[nodiscard]] const std::vector<LabsDescription>& getLabs() const { return labs; }
    protected:
        /**
 * @brief Валидация параметров лабораторных работ
 * @override
 * @throw std::invalid_argument Если:
 *         - продолжительность отрицательна
 *         - количество работ не в диапазоне 1-2
 *         - дата начала некорректна
 *         - суммарная трудоемкость работ не соответствует выделенным часам
 *
 * Реализация чисто виртуального метода из базового класса Component.
 */
        void validate() override;
    };
}
#endif //LAB3_V1_LABS_H