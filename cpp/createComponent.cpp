//
// Created by user on 28.11.2025.
//

#include "../include/createComponent.h"
#include <set>
#include "../include/lecture.h"
#include "../include/labs.h"
#include "../include/seminar.h"
#include"../include/input_utils.h"


namespace CreateComponents {
    std::unique_ptr<Components::Component> createComponent::createLecture() {
        std::cout << "\n--- Creating Lecture ---\n";

        int hours = InputUtils::readValue<int>("Enter hours: ", 1, 1000);
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::set<std::string> groups;
        std::cout << "Enter groups (type 'done' to finish):\n";
        std::string group;
        while (true) {
            std::cout << "Group: ";
            std::getline(std::cin, group);
            if (group == "done") break;
            if (!group.empty()) groups.insert(group);
        }

        std::string annotation;
        std::cout << "Enter annotation: ";
        std::getline(std::cin, annotation);

        auto lecture = std::make_unique<Lecture::Lecture>(hours, groups, annotation);

        // Добавляем формы контроля
        std::cout << "Add control forms (1-Exam, 2-Zachet, 0-done):\n";
        int choice;
        while (true) {
            std::cout << "Choice: ";
            std::cin >> choice;
            if (choice == 0) break;

            switch (choice) {
                case 1: lecture->addControlForm(Components::ControlForms::EXAM); break;
                case 2: lecture->addControlForm(Components::ControlForms::ZACHET); break;
                default: std::cout << "Invalid choice!\n";
            }
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return lecture;
    }

    std::unique_ptr<Components::Component> createComponent::createSeminar() {
        std::cout << "\n--- Creating Seminar ---\n";
        int hours = InputUtils::readValue<int>("Enter hours: ", 1, 1000);
        int day = InputUtils::readValue<int>("Enter day: ", 1, 31);
        int month = InputUtils::readValue<int>("Enter month: ", 1, 12);
        int year = InputUtils::readValue<int>("Enter year: ", 2000, 2100);

        auto seminar = std::make_unique<Seminars::Seminar>(hours, day, month, year);

        std::cout << "Add middle control forms (1-Exam, 2-KR, 3-Zachet, 4-DZ, 0-done):\n";
        int choice;
        while (true) {
            std::cout << "Choice: ";
            std::cin >> choice;
            if (choice == 0) break;

            switch (choice) {
                case 1: seminar->addMiddleControl(Components::ControlForms::EXAM); break;
                case 2: seminar->addMiddleControl(Components::ControlForms::KR); break;
                case 3: seminar->addMiddleControl(Components::ControlForms::ZACHET); break;
                case 4: seminar->addMiddleControl(Components::ControlForms::DZ); break;
                default: std::cout << "Invalid choice!\n";
            }
        }

        return seminar;
    }

    std::unique_ptr<Components::Component> createComponent::createLabs() {
        std::cout << "\n--- Creating Labs ---\n";

        int hours = InputUtils::readValue<int>("Enter hours: ", 1, 1000);
        int duration = InputUtils::readValue<int>("Enter duration: ", 1, 1000);
        int day = InputUtils::readValue<int>("Enter day: ", 1, 31);
        int month = InputUtils::readValue<int>("Enter month: ", 1, 12);
        int year = InputUtils::readValue<int>("Enter year: ", 2000, 2100);
        int countLabs = InputUtils::readValue<int>("Enter count Labs: ", 1, 2);

        std::vector<Labki::LabsDescription> labsDescriptions;
        for (int i = 0; i < countLabs; ++i) {
            std::string indexLab;

            std::cout << "\nLab " << (i + 1) << ":\n";
            std::cout << "Enter index: ";
            std::cin >> indexLab;
            int capacity = InputUtils::readValue<int>("Enter capacity: ", 1, 1000);

            labsDescriptions.emplace_back(indexLab, capacity);
        }

        return std::make_unique<Labki::Labs>(hours, duration, day, month, year, labsDescriptions);
    }

}