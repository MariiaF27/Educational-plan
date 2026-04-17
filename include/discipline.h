//
    // Created by user on 05.11.2025.
    //

    #ifndef LAB3_V1_DISCIPLINE_H
    #define LAB3_V1_DISCIPLINE_H

#include <list>

    #include"component.h"
    #include<vector>

namespace Discipline {
    /**
 * @class Discipline
 * @brief Класс, представляющий учебную дисциплину
 *
 * Класс инкапсулирует информацию об учебной дисциплине, включая её название,
 * шифр и коллекцию учебных компонентов (лекций, семинаров и т.д.).
 * Управляет временем жизни компонентов (владеет указателями).
 */
    class Discipline {

    private:
        std::string name;
        std::string chipher;
        std::vector<Components::Component*> components;
        /**
         * @brief Валидация данных дисциплины
         * @throw std::invalid_argument Если:
         *         - название дисциплины пустое
         *         - шифр дисциплины пустой
         *         - в коллекции компонентов есть nullptr
         *
         * Проверяет корректность данных дисциплины перед выполнением операций.
         */
        void validate() const;
    public:
        /**
 * @brief Конструктор класса Discipline
 * @param name Название учебной дисциплины
 * @param chipher Шифр (код) дисциплины
 * @param components Вектор указателей на учебные компоненты
 * @throw std::invalid_argument Если параметры некорректны (см. validate())
 *
 * Создает объект Discipline с указанными параметрами.
 * Класс принимает владение над переданными компонентами.
 */
        Discipline(std::string name, std::string chipher, std::vector<Components::Component*> components);

        /**
         * @brief Деструктор класса Discipline
         *
         * Освобождает память, занятую всеми компонентами дисциплины.
         */
        ~Discipline();
        /**
          * @brief Получение названия дисциплины
          * @return Константная ссылка на строку с названием дисциплины
          */
        [[nodiscard]] const std::string& getName() const;
        /**
   * @brief Получение шифра дисциплины
   * @return Константная ссылка на строку с шифром дисциплины
   */
        [[nodiscard]] const std::string& getChipher() const;
        /**
          * @brief Установка нового названия дисциплины
          * @param name Новое название дисциплины
          * @throw std::invalid_argument Если название пустое
          */
        void setName(const std::string& name);
        /**
 * @brief Установка нового шифра дисциплины
 * @param chipher Новый шифр дисциплины
 * @throw std::invalid_argument Если шифр пустой
 */
        void setChipher(const std::string& chipher);
        /**
         * @brief Удаление компонента по индексу
         * @param index Индекс удаляемого компонента (начиная с 0)
         * @throw std::out_of_range Если индекс выходит за пределы вектора
         *
         * Удаляет компонент с указанным индексом из коллекции.
         * Освобождает память, занятую удаляемым компонентом.
         */
        void removeComponent(size_t index);
        /**
 * @brief Добавление нового компонента
 * @param comp Указатель на добавляемый компонент
 * @throw std::invalid_argument Если comp является nullptr
 *
 * Добавляет новый компонент в конец коллекции.
 * Класс принимает владение над переданным компонентом.
 */
        void addComponent(Components::Component* comp);
        /**
         * @brief Вывод полной информации о дисциплине
         *
         * Выводит в стандартный поток вывода информацию о дисциплине:
         * название, шифр, количество компонентов и детальную информацию о каждом компоненте.
         */
        void show() const;
        /**
         * @brief Получение компонента по индексу
         * @param index Индекс компонента (начиная с 0)
         * @return Указатель на компонент (не владеющий)
         * @throw std::out_of_range Если индекс выходит за пределы вектора
         */
        [[nodiscard]] Components::Component* getComponent(size_t index) const;
        /**
   * @brief Получение количества компонентов в дисциплине
   * @return Количество компонентов в коллекции
   */
        [[nodiscard]] size_t getComponentCount() const;
        /**
         * @brief Расчет общего количества часов по дисциплине
         * @return Сумма часов всех компонентов дисциплины
         *
         * Проходит по всем компонентам и суммирует их часы.
         * Возвращает 0, если в дисциплине нет компонентов.
         */
        [[nodiscard]] int calculateTotalHours() const;

        /**
            * @brief Очистка всех компонентов дисциплины
            *
            * Удаляет все компоненты из коллекции и освобождает занимаемую ими память.
            * После вызова этого метода коллекция компонентов становится пустой.
            */
        void clearComponents();

    };
}
#endif //LAB3_V1_DISCIPLINE_H