
#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../include/my_unordered_map.h"
#include "../include/vector.h"
#include "../include/component.h"
#include "../include/lecture.h"
#include "../include/seminar.h"
#include "../include/labs.h"
#include "../include/discipline.h"
#include "../include/sclHashTable.h"
//#include <vector>
#include <string>
#include <iostream>

    TEST_CASE("Vector basic operations", "[vector]") {
        MyContainers::vector<int> vec;

        SECTION("Default constructor") {
            REQUIRE(vec.size() == 0);
            REQUIRE(vec.capacity() == 0);
            REQUIRE(vec.empty() == true);
        }

        SECTION("Push back and size") {
            vec.push_back(1);
            REQUIRE(vec.size() == 1);
            REQUIRE(vec[0] == 1);

            vec.push_back(2);
            vec.push_back(3);
            REQUIRE(vec.size() == 3);
            REQUIRE(vec[0] == 1);
            REQUIRE(vec[1] == 2);
            REQUIRE(vec[2] == 3);
        }

        SECTION("Reserve") {
            vec.reserve(10);
            REQUIRE(vec.capacity() >= 10);
            REQUIRE(vec.size() == 0);

            for (int i = 0; i < 5; ++i) {
                vec.push_back(i);
            }
            REQUIRE(vec.size() == 5);
            REQUIRE(vec.capacity() >= 10);
        }

        SECTION("Move constructor") {
            vec.push_back(1);
            vec.push_back(2);

            MyContainers::vector<int> vec2(std::move(vec));
            REQUIRE(vec2.size() == 2);
            REQUIRE(vec2[0] == 1);
            REQUIRE(vec2[1] == 2);
            REQUIRE(vec.size() == 0); // перемещенный объект пуст
            REQUIRE(vec.capacity() == 0);
        }

        SECTION("Iterator") {
            vec.push_back(10);
            vec.push_back(20);
            vec.push_back(30);

            int sum = 0;
            for (auto it = vec.begin(); it != vec.end(); ++it) {
                sum += *it;
            }
            REQUIRE(sum == 60);

            // Range-based for loop
            sum = 0;
            for (int val : vec) {
                sum += val;
            }
            REQUIRE(sum == 60);
        }
    }

    TEST_CASE("Vector with custom types", "[vector]") {
        MyContainers::vector<std::string> str_vec;

        str_vec.push_back("Hello");
        str_vec.push_back("World");
        str_vec.push_back("!");

        REQUIRE(str_vec.size() == 3);
        REQUIRE(str_vec[0] == "Hello");
        REQUIRE(str_vec[1] == "World");
        REQUIRE(str_vec[2] == "!");

        // Test move semantics
        std::string long_str = "This is a very long string";
        str_vec.push_back(std::move(long_str));
        REQUIRE(str_vec[3] == "This is a very long string");
        REQUIRE(long_str.empty()); // была перемещена
    }

    TEST_CASE("Unordered_map basic operations", "[unordered_map]") {
        MyContainers::unordered_map<int, std::string> map;

        SECTION("Empty map") {
            REQUIRE(map.size() == 0);
            REQUIRE(map.empty() == true);
            REQUIRE(map.bucket_count() > 0);
        }

        SECTION("Insert and find") {
            auto [it1, inserted1] = map.insert(1, "one");
            REQUIRE(inserted1 == true);
            REQUIRE(map.size() == 1);
            REQUIRE(it1->second == "one");

            auto [it2, inserted2] = map.insert(2, "two");
            REQUIRE(inserted2 == true);
            REQUIRE(map.size() == 2);

            auto [it3, inserted3] = map.insert(1, "ONE"); // существующий ключ
            REQUIRE(inserted3 == false);
            REQUIRE(map.size() == 2); // размер не изменился
            REQUIRE(it3->second == "one"); // значение не перезаписано
        }

        SECTION("Contains") {
            map.insert(1, "one");
            map.insert(2, "two");

            REQUIRE(map.contains(1) == true);
            REQUIRE(map.contains(2) == true);
            REQUIRE(map.contains(3) == false);
        }

        SECTION("Find") {
            map.insert(10, "ten");
            map.insert(20, "twenty");

            auto it1 = map.find(10);
            REQUIRE(it1 != map.end());
            REQUIRE(it1->second == "ten");

            auto it2 = map.find(99);
            REQUIRE(it2 == map.end());
        }

        SECTION("Erase") {
            map.insert(1, "one");
            map.insert(2, "two");
            map.insert(3, "three");

            REQUIRE(map.erase(2) == true);
            REQUIRE(map.size() == 2);
            REQUIRE(map.contains(2) == false);
            REQUIRE(map.contains(1) == true);
            REQUIRE(map.contains(3) == true);

            REQUIRE(map.erase(99) == false); // несуществующий ключ
            REQUIRE(map.size() == 2);
        }

        SECTION("Clear") {
            map.insert(1, "one");
            map.insert(2, "two");

            map.clear();
            REQUIRE(map.size() == 0);
            REQUIRE(map.empty() == true);
            REQUIRE(map.contains(1) == false);
        }

        SECTION("Iteration") {
            map.insert(1, "one");
            map.insert(2, "two");
            map.insert(3, "three");

            int count = 0;
            for (const auto& pair : map) {
                ++count;
                REQUIRE(pair.first >= 1);
                REQUIRE(pair.first <= 3);
                REQUIRE(!pair.second.empty());
            }
            REQUIRE(count == 3);
        }

        SECTION("Load factor") {
            for (int i = 0; i < 100; ++i) {
                map.insert(i, "value_" + std::to_string(i));
            }

            REQUIRE(map.size() == 100);
            REQUIRE(map.load_factor() > 0.0);
            REQUIRE(map.load_factor() <= 1.0); // наш MAX_LOAD_FACTOR = 1.0
        }
    }

    TEST_CASE("Unordered_map with string keys", "[unordered_map]") {
        MyContainers::unordered_map<std::string, int> word_count;

        word_count.insert("apple", 5);
        word_count.insert("banana", 3);
        word_count.insert("cherry", 7);

        REQUIRE(word_count.size() == 3);
        REQUIRE(word_count.contains("apple") == true);
        REQUIRE(word_count.find("banana")->second == 3);

        word_count.erase("banana");
        REQUIRE(word_count.size() == 2);
        REQUIRE(word_count.contains("banana") == false);
    }

    TEST_CASE("Unordered_map rehash", "[unordered_map]") {
        MyContainers::unordered_map<int, int> map;

        size_t initial_buckets = map.bucket_count();

        // Добавляем много элементов для trigger rehash
        for (int i = 0; i < 1000; ++i) {
            map.insert(i, i * 100);
        }

        REQUIRE(map.size() == 1000);
        REQUIRE(map.bucket_count() > initial_buckets); // должен был произойти rehash

        // Проверяем, что все элементы доступны после rehash
        for (int i = 0; i < 1000; ++i) {
            REQUIRE(map.contains(i) == true);
            auto it = map.find(i);
            REQUIRE(it != map.end());
            REQUIRE(it->second == i * 100);
        }
    }

    TEST_CASE("Pair structure", "[pair]") {
        MyContainers::pair<int, std::string> p1(1, "one");
        MyContainers::pair<int, std::string> p2(1, "one");
        MyContainers::pair<int, std::string> p3(2, "two");

        REQUIRE(p1.first == 1);
        REQUIRE(p1.second == "one");
        REQUIRE(p1 == p2);
        REQUIRE(!(p1 == p3));
    }


    TEST_CASE("Component base class", "[component]") {
        // Нельзя тестировать абстрактный класс напрямую
        // Тестируем через наследников
    }

    TEST_CASE("Date validation", "[date]") {
        SECTION("Valid date") {
            REQUIRE_NOTHROW(Components::Date(1, 1, 2025));
            REQUIRE_NOTHROW(Components::Date(29, 2, 2024)); // високосный
            REQUIRE_NOTHROW(Components::Date(31, 12, 2025));
        }

        SECTION("Invalid date") {
            REQUIRE_THROWS_AS(Components::Date(0, 1, 2025), std::invalid_argument);
            REQUIRE_THROWS_AS(Components::Date(32, 1, 2025), std::invalid_argument);
            REQUIRE_THROWS_AS(Components::Date(29, 2, 2023), std::invalid_argument); // не високосный
            REQUIRE_THROWS_AS(Components::Date(31, 4, 2025), std::invalid_argument);
            REQUIRE_THROWS_AS(Components::Date(1, 0, 2025), std::invalid_argument);
            REQUIRE_THROWS_AS(Components::Date(1, 13, 2025), std::invalid_argument);
            REQUIRE_THROWS_AS(Components::Date(1, 1, 1999), std::invalid_argument); // год < 2000
            REQUIRE_THROWS_AS(Components::Date(1, 1, 2101), std::invalid_argument); // год > 2100
        }

        SECTION("Date toString") {
            Components::Date date(15, 6, 2025);
            REQUIRE(date.toString() == "15/06/2025");
        }
    }

    TEST_CASE("Lecture creation and methods", "[lecture]") {
        std::set<std::string> groups = {"IKBO-01-23", "IKBO-02-23"};

        SECTION("Valid lecture") {
            REQUIRE_NOTHROW(Lecture::Lecture(36, groups, "Introduction to C++"));

            Lecture::Lecture lecture(36, groups, "Introduction to C++");
            REQUIRE(lecture.getHours() == 36);
            REQUIRE(lecture.getType() == "Lecture");
            REQUIRE(lecture.getGroups().size() == 2);
            REQUIRE(lecture.getAnnotation() == "Introduction to C++");
            REQUIRE(lecture.getControlForm().empty()); // изначально пусто
        }

        SECTION("Invalid lecture") {
            std::set<std::string> empty_groups;
            REQUIRE_THROWS_AS(Lecture::Lecture(36, empty_groups, "Test"), std::invalid_argument);
            REQUIRE_THROWS_AS(Lecture::Lecture(-10, groups, "Test"), std::invalid_argument);
            REQUIRE_THROWS_AS(Lecture::Lecture(36, groups, ""), std::invalid_argument);
        }

        SECTION("Control forms") {
            Lecture::Lecture lecture(36, groups, "Introduction to C++");
            lecture.addControlForm(Components::ControlForms::EXAM);
            lecture.addControlForm(Components::ControlForms::ZACHET);

            REQUIRE(lecture.getControlForm().size() == 2);
            REQUIRE(lecture.getControlForm().count(Components::ControlForms::EXAM) == 1);
            REQUIRE(lecture.getControlForm().count(Components::ControlForms::ZACHET) == 1);

            lecture.removeControlForm(Components::ControlForms::EXAM);
            REQUIRE(lecture.getControlForm().size() == 1);
        }
        SECTION("Lecture setters") {
            //std::set<std::string> groups = {"GROUP1", "GROUP2"};
            Lecture::Lecture lecture(36, groups, "Intro");

            lecture.setAnnotation("New Annotation");
            REQUIRE(lecture.getAnnotation() == "New Annotation");

            REQUIRE_THROWS_AS(lecture.setAnnotation(""), std::invalid_argument);

            std::set<std::string> new_groups = {"GROUP3"};
            lecture.setGroups(new_groups);
            REQUIRE(lecture.getGroups() == new_groups);

            REQUIRE_THROWS_AS(lecture.setGroups({}), std::invalid_argument);
        }
    }

    TEST_CASE("Seminar creation and methods", "[seminar]") {
        SECTION("Valid seminar") {
            REQUIRE_NOTHROW(Seminars::Seminar(18, 1, 10, 2025));

            Seminars::Seminar seminar(18, 1, 10, 2025);
            REQUIRE(seminar.getHours() == 18);
            REQUIRE(seminar.getType() == "Seminar");
            REQUIRE(seminar.getStartDate().day == 1);
            REQUIRE(seminar.getStartDate().month == 10);
            REQUIRE(seminar.getStartDate().year == 2025);
        }

        SECTION("Seminar with control forms") {
            Seminars::Seminar seminar(18, 1, 10, 2025,
                {Components::ControlForms::KR, Components::ControlForms::DZ});

            REQUIRE(seminar.getMiddleControlForm().size() == 2);

            seminar.addMiddleControl(Components::ControlForms::EXAM);
            REQUIRE(seminar.getMiddleControlForm().size() == 3);

            seminar.delMiddleControl(Components::ControlForms::KR);
            REQUIRE(seminar.getMiddleControlForm().size() == 2);
        }

        SECTION("Invalid seminar") {
            REQUIRE_THROWS_AS(Seminars::Seminar(-10, 1, 10, 2025), std::invalid_argument);
            REQUIRE_THROWS_AS(Seminars::Seminar(18, 32, 10, 2025), std::invalid_argument); // невалидная дата
        }
        SECTION("Middle control forms management") {
            Seminars::Seminar seminar(18, 1, 10, 2025);

            seminar.addMiddleControl(Components::ControlForms::ZACHET);
            REQUIRE(seminar.getMiddleControlForm().size() == 1);

            seminar.addMiddleControl(Components::ControlForms::EXAM);
            REQUIRE(seminar.getMiddleControlForm().size() == 2);

            seminar.delMiddleControl(Components::ControlForms::ZACHET);
            REQUIRE(seminar.getMiddleControlForm().size() == 1);

            REQUIRE_NOTHROW(seminar.show());
        }
    }

    TEST_CASE("Labs creation and methods", "[labs]") {
        std::vector<Labki::LabsDescription> descriptions = {
            Labki::LabsDescription("LAB1", 20),
            Labki::LabsDescription("LAB2", 25)
        };

        SECTION("Valid labs") {
            REQUIRE_NOTHROW(Labki::Labs(24, 4, 10, 10, 2025, descriptions));

            Labki::Labs labs(24, 4, 10, 10, 2025, descriptions);
            REQUIRE(labs.getHours() == 24);
            REQUIRE(labs.getType() == "Labs");
            REQUIRE(labs.getDuration() == 4);
            REQUIRE(labs.getCountLabs() == 2);
            REQUIRE(labs.getLabsDescription().size() == 2);
            REQUIRE(labs.getLabsDescription()[0].getIndexLab() == "LAB1");
            REQUIRE(labs.getLabsDescription()[0].getCapacity() == 20);
        }

        SECTION("Invalid labs") {
            // Слишком много лабораторий
            std::vector<Labki::LabsDescription> too_many = {
                Labki::LabsDescription("LAB1", 20),
                Labki::LabsDescription("LAB2", 25),
                Labki::LabsDescription("LAB3", 30)
            };
            REQUIRE_THROWS_AS(Labki::Labs(24, 4, 10, 10, 2025, too_many), std::invalid_argument);

            // Невалидная capacity
            REQUIRE_THROWS_AS([]{
                   std::vector<Labki::LabsDescription> bad = { Labki::LabsDescription("LAB1", 0) };
                 Labki::Labs(24, 4, 10, 10, 2025, bad);
              }(), std::invalid_argument);

            // Невалидная дата
            REQUIRE_THROWS_AS(Labki::Labs(24, 4, 32, 10, 2025, descriptions), std::invalid_argument);

            // Невалидная продолжительность
            REQUIRE_THROWS_AS(Labki::Labs(24, -4, 10, 10, 2025, descriptions), std::invalid_argument);
        }
        SECTION("LabsDescription setters and validation") {
            Labki::LabsDescription desc;
            desc.setIndexLab("LAB1");
            REQUIRE(desc.getIndexLab() == "LAB1");

            desc.setCapacity(30);
            REQUIRE(desc.getCapacity() == 30);

            // Инвалидная capacity
            REQUIRE_THROWS_AS(desc.setCapacity(0), std::invalid_argument);
            REQUIRE_THROWS_AS(desc.setCapacity(-5), std::invalid_argument);
        }

        SECTION("Labs input and show") {
            // Тестируем, что методы не крашатся (input с mock, но можно просто вызвать)
            // Поскольку input использует cin — лучше проверить, что show не бросает на валидных данных
            std::vector<Labki::LabsDescription> descs = {{"LAB1", 20}, {"LAB2", 25}};
            Labki::Labs labs(24, 4, 10, 10, 2025, descs);

            REQUIRE_NOTHROW(labs.showLabsDescription());
            REQUIRE_NOTHROW(labs.show());
        }
    }

    TEST_CASE("Discipline creation and methods", "[discipline]") {
        std::vector<Components::Component*> components;

        SECTION("Valid discipline") {
            std::set<std::string> groups = {"GROUP1"};

            // Создаём компоненты для первого Discipline
            auto* lecture1 = new Lecture::Lecture(36, groups, "Lecture 1");
            std::vector<Components::Component*> comp1 = {lecture1};

            REQUIRE_NOTHROW(Discipline::Discipline("Mathematics", "MATH101", comp1));

            // Создаём НОВЫЕ компоненты для второго Discipline
            auto* lecture2 = new Lecture::Lecture(36, groups, "Lecture 1");
            std::vector<Components::Component*> comp2 = {lecture2};

            Discipline::Discipline disc("Mathematics", "MATH101", comp2);
            REQUIRE(disc.getName() == "Mathematics");
            REQUIRE(disc.getChipher() == "MATH101");
            REQUIRE(disc.getComponentCount() == 1);
            REQUIRE(disc.calculateTotalHours() == 36);

            // Если Discipline владеет памятью — ничего не удаляем (деструктор сделает)
            // Если не владеет — нужно delete lecture1 и lecture2, но у тебя владеет → ок
        }

        SECTION("Invalid discipline") {
            REQUIRE_THROWS_AS(Discipline::Discipline("", "MATH101", components), std::invalid_argument);
            REQUIRE_THROWS_AS(Discipline::Discipline("Mathematics", "", components), std::invalid_argument);

            // Слишком много компонентов
            std::vector<Components::Component*> too_many_components(4, nullptr);
            REQUIRE_THROWS_AS(Discipline::Discipline("Math", "MATH101", too_many_components),
                             std::invalid_argument);
            for (auto* comp : too_many_components) {
                delete comp;
            }
        }

        SECTION("Discipline with multiple components") {
            std::set<std::string> groups = {"GROUP1"};
            components.push_back(new Lecture::Lecture(36, groups, "Lecture"));
            components.push_back(new Seminars::Seminar(18, 1, 10, 2025));

            Discipline::Discipline disc("Physics", "PHYS101", components);
            REQUIRE(disc.getComponentCount() == 2);
            REQUIRE(disc.calculateTotalHours() == 54); // 36 + 18

            Components::Component* extra = new Seminars::Seminar(12, 5, 11, 2025);
            disc.addComponent(extra);
            REQUIRE(disc.getComponentCount() == 3);
            REQUIRE(disc.calculateTotalHours() == 66); // 36 + 18 + 12

            // Нельзя добавить четвертый компонент
            Components::Component* extra_component = new Lecture::Lecture(10, groups, "Extra");
            REQUIRE_THROWS_AS(disc.addComponent(extra_component), std::out_of_range);
            delete extra_component;
        }
    }

    TEST_CASE("ControlFormToString", "[component]") {
        REQUIRE(Components::ControlFormToString(Components::ControlForms::EXAM) == "Exam");
        REQUIRE(Components::ControlFormToString(Components::ControlForms::KR) == "KR");
        REQUIRE(Components::ControlFormToString(Components::ControlForms::ZACHET) == "Zachet");
        REQUIRE(Components::ControlFormToString(Components::ControlForms::DZ) == "DZ");
    }

    TEST_CASE("Component setHours", "[component]") {
        Seminars::Seminar seminar(18, 1, 10, 2025);
        REQUIRE(seminar.getHours() == 18);
        SECTION("Valid hours change") {
            seminar.setHours(36);
            REQUIRE(seminar.getHours() == 36);
        }

        SECTION("Invalid hours") {
            REQUIRE_THROWS_AS(seminar.setHours(-10), std::invalid_argument);
            //REQUIRE(seminar.getHours() == 18);
        }
    }

    TEST_CASE("Lecture setter", "[lecture]") {
        std::set<std::string> groups = {"GROUP1", "GROUP2"};
        Lecture::Lecture lecture(36, groups, "Annotation");
        SECTION("set groups") {
            std::set<std::string> new_groups = {"new_group1", "new_group2", "new_group3"};
            lecture.setGroups(new_groups);
            REQUIRE(lecture.getGroups().size()==3);
            REQUIRE(lecture.getGroups().count("new_group1") == 1);
            REQUIRE(lecture.getGroups().count("GROUP1")==0);
        }

        SECTION("Set annotation") {
            lecture.setAnnotation("new annotation");
            REQUIRE(lecture.getAnnotation() == "new annotation");
        }

        SECTION("set empty annotation") {
            REQUIRE_THROWS_AS(lecture.setAnnotation(""), std::invalid_argument);
        }
    }

    TEST_CASE("Seminar setters", "[seminar]") {
        Seminars::Seminar seminar(18, 1, 10, 2025);
        SECTION("setter data") {
            Components::Date new_start_date(15, 9, 2024);
            seminar.setStartDate(new_start_date);
            REQUIRE(seminar.getStartDate().day == 15);
            REQUIRE(seminar.getStartDate().month == 9);
            REQUIRE(seminar.getStartDate().year == 2024);
        }

        SECTION("setter invalid date") {

            REQUIRE_THROWS_AS([&]() {
                Components::Date invalid(32, 9, 2025);
                seminar.setStartDate(invalid);
            }(), std::invalid_argument);

            // Если есть другие проверки — тоже в лямбду
        }
    }

    TEST_CASE("Labs and LabsDescription setters", "[labs]") {
        std::vector<Labki::LabsDescription> descriptions = {
            Labki::LabsDescription("Lab1", 12),
            Labki::LabsDescription("Lab2", 21)
        };
        Labki::Labs labs(15, 30, 1, 9, 2025, descriptions);

        SECTION("setDuration") {
            labs.setDuration(4);
            REQUIRE(labs.getDuration()==4);
        }
        SECTION("setDuration ivalid") {
            REQUIRE_THROWS_AS(labs.setDuration(-1), std::invalid_argument);
        }
        SECTION("setCountLAbs") {
            labs.setCountLabs(1);
            REQUIRE(labs.getCountLabs()==1);
            REQUIRE_THROWS_AS(labs.setCountLabs(3), std::invalid_argument);
            REQUIRE_THROWS_AS(labs.setCountLabs(0), std::invalid_argument);
        }

        SECTION("setStartDate") {
            Components::Date new_start_date(15, 9, 2024);
            labs.setStartDate(new_start_date);
            REQUIRE(labs.getStartDate().day == 15);
            REQUIRE(labs.getStartDate().month == 9);
            REQUIRE(labs.getStartDate().year == 2024);
        }

        SECTION("LabDescription setters") {
            Labki::LabsDescription labs_description("lab1", 12);
            REQUIRE(labs_description.getIndexLab() == "lab1");
            REQUIRE(labs_description.getCapacity() == 12);

            labs_description.setIndexLab("lab2");
            REQUIRE(labs_description.getIndexLab() == "lab2");
            labs_description.setCapacity(4);
            REQUIRE(labs_description.getCapacity() == 4);

            REQUIRE_THROWS_AS(labs_description.setCapacity(0), std::invalid_argument);
            REQUIRE_THROWS_AS(labs_description.setCapacity(-2), std::invalid_argument);
        }
    }

    TEST_CASE("Discipline advanced methods", "[discipline]") {
        std::set<std::string> groups = {"GROUP1"};
        std::vector<Components::Component*> components;
        components.push_back(new Lecture::Lecture(36, groups, "Lecture"));
        components.push_back(new Seminars::Seminar(18, 1, 10, 2025));

        Discipline::Discipline disc("Physics", "PHYS101", components);

        SECTION("removeComponent") {
            REQUIRE(disc.getComponentCount() == 2);

            disc.removeComponent(0); // удаляем лекцию
            REQUIRE(disc.getComponentCount() == 1);
            REQUIRE(disc.getComponent(0)->getType() == "Seminar");
            REQUIRE(disc.calculateTotalHours() == 18);

            // Удаление несуществующего индекса
            REQUIRE_THROWS_AS(disc.removeComponent(5), std::out_of_range);
        }

        SECTION("clearComponents") {
            disc.clearComponents();
            REQUIRE(disc.getComponentCount() == 0);
            REQUIRE(disc.calculateTotalHours() == 0);

            // После очистки можно снова добавлять
            disc.addComponent(new Lecture::Lecture(10, groups, "New Lecture"));
            REQUIRE(disc.getComponentCount() == 1);
        }

        SECTION("setName and setChipher") {
            disc.setName("Advanced Physics");
            REQUIRE(disc.getName() == "Advanced Physics");

            disc.setChipher("PHYS201");
            REQUIRE(disc.getChipher() == "PHYS201");

            // Невалидные значения
            REQUIRE_THROWS_AS(disc.setName(""), std::invalid_argument);
            REQUIRE_THROWS_AS(disc.setChipher(""), std::invalid_argument);
        }

        SECTION("getComponent out of range") {
            REQUIRE_THROWS_AS(disc.getComponent(10), std::out_of_range);
        }
    }

    TEST_CASE("HashTable (Educational Plan)", "[hashtable]") {
        sclHashTable::HashTable table;

        SECTION("Empty table") {
            REQUIRE(table.empty() == true);
            REQUIRE(table.size() == 0);
            REQUIRE(table.getAllDisciplines().size() == 0);
        }

        SECTION("Add and get discipline") {
            auto disc = std::make_unique<Discipline::Discipline>(
                "Math", "MATH101", std::vector<Components::Component*>{});

            table.addDiscipline(std::move(disc));
            REQUIRE(table.empty() == false);
            REQUIRE(table.size() == 1);
            REQUIRE(table.contains("MATH101") == true);

            auto* found = table.getDiscipline("MATH101");
            REQUIRE(found != nullptr);
            REQUIRE(found->getName() == "Math");

            // Несуществующий шифр
            REQUIRE(table.getDiscipline("INVALID") == nullptr);
        }

        SECTION("Remove discipline") {
            auto disc1 = std::make_unique<Discipline::Discipline>(
                "Math", "MATH101", std::vector<Components::Component*>{});
            table.addDiscipline(std::move(disc1));

            REQUIRE(table.removeDiscipline("MATH101") == true);
            REQUIRE(table.size() == 0);
            REQUIRE(table.contains("MATH101") == false);

            // Удаление несуществующего
            REQUIRE(table.removeDiscipline("INVALID") == false);
        }

        SECTION("Multiple disciplines") {
            auto disc1 = std::make_unique<Discipline::Discipline>(
                "Math", "MATH101", std::vector<Components::Component*>{});
            auto disc2 = std::make_unique<Discipline::Discipline>(
                "Physics", "PHYS101", std::vector<Components::Component*>{});

            table.addDiscipline(std::move(disc1));
            table.addDiscipline(std::move(disc2));

            REQUIRE(table.size() == 2);
            REQUIRE(table.contains("MATH101") == true);
            REQUIRE(table.contains("PHYS101") == true);

            auto disciplines = table.getAllDisciplines();
            REQUIRE(disciplines.size() == 2);
        }

        SECTION("Add duplicate cipher should throw") {
            auto disc1 = std::make_unique<Discipline::Discipline>(
                "Math", "MATH101", std::vector<Components::Component*>{});
            table.addDiscipline(std::move(disc1));

            auto disc2 = std::make_unique<Discipline::Discipline>(
                "Another Math", "MATH101", std::vector<Components::Component*>{});
            REQUIRE_THROWS_AS(table.addDiscipline(std::move(disc2)), std::invalid_argument);
        }

        SECTION("Clear table") {
            auto disc = std::make_unique<Discipline::Discipline>(
                "Math", "MATH101", std::vector<Components::Component*>{});
            table.addDiscipline(std::move(disc));

            table.clearTable();
            REQUIRE(table.empty() == true);
            REQUIRE(table.size() == 0);
        }

        SECTION("Show methods don't crash") {
            // Просто проверяем, что методы не падают
            REQUIRE_NOTHROW(table.showEducationalPlan());
            REQUIRE_NOTHROW(table.showDetailed());

            // С данными
            auto disc = std::make_unique<Discipline::Discipline>(
                "Math", "MATH101", std::vector<Components::Component*>{});
            table.addDiscipline(std::move(disc));

            REQUIRE_NOTHROW(table.showEducationalPlan());
            REQUIRE_NOTHROW(table.showDetailed());
        }
    }

    TEST_CASE("HashTable percentage calculations", "[hashtable][multithreading]") {
        sclHashTable::HashTable table;

        SECTION("Empty table calculation") {
            REQUIRE_NOTHROW(table.calculatePercentagesSingleThread());
            REQUIRE_NOTHROW(table.calculatePercentagesMultithreaded(2));
        }

        SECTION("Single discipline calculation") {
            std::set<std::string> groups = {"GROUP1"};
            std::vector<Components::Component*> components;
            components.push_back(new Lecture::Lecture(36, groups, "Lecture"));
            components.push_back(new Seminars::Seminar(18, 1, 10, 2025));
            components.push_back(new Labki::Labs(24, 4, 10, 10, 2025,
                {Labki::LabsDescription("LAB1", 20)}));

            auto disc = std::make_unique<Discipline::Discipline>(
                "Test", "TEST101", components);
            table.addDiscipline(std::move(disc));

            REQUIRE_NOTHROW(table.calculatePercentagesSingleThread());
            REQUIRE_NOTHROW(table.calculatePercentagesMultithreaded(2));
            REQUIRE_NOTHROW(table.calculatePercentagesMultithreaded(0)); // auto
        }

        SECTION("Multiple disciplines for multithreading") {
            // Создаём несколько дисциплин для тестирования многопоточности
            for (int i = 0; i < 10; ++i) {
                std::set<std::string> groups = {"GROUP" + std::to_string(i)};
                std::vector<Components::Component*> components;
                components.push_back(new Lecture::Lecture(30 + i, groups, "Lecture " + std::to_string(i)));

                auto disc = std::make_unique<Discipline::Discipline>(
                    "Course " + std::to_string(i),
                    "CODE" + std::to_string(i),
                    components);
                table.addDiscipline(std::move(disc));
            }

            REQUIRE(table.size() == 10);
            REQUIRE_NOTHROW(table.calculatePercentagesSingleThread());
            REQUIRE_NOTHROW(table.calculatePercentagesMultithreaded(4));
        }
    }

    // Очистка памяти для компонентов в тестах Discipline
    struct ComponentCleanup {
        std::vector<Components::Component*> components;

        ~ComponentCleanup() {
            for (auto* comp : components) {
                delete comp;
            }
        }
    };
