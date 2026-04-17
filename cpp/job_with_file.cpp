#include "../include/job_with_file.h"

//#include <pstl/glue_execution_defs.h>

#include "../include/sclHashTable.h"
#include "../include/lecture.h"
#include "../include/seminar.h"
#include "../include/labs.h"
#include "../include/discipline.h"



namespace JobWithFile {
     bool job_with_file::saveToFile(const sclHashTable::HashTable& table, std::string_view filename) {
        std::ofstream file(filename.data());
        if (!file) {
            throw std::runtime_error(std::format("Cannot open file '{}' for writing", filename));
        }
         auto disciplines = table.getAllDisciplines();
        file << disciplines.size() << std::endl;

        for (const auto& discipline : disciplines) {
            file << discipline->getName() << std::endl;
            file << discipline->getChipher() << std::endl;
            file << discipline->getComponentCount() << std::endl;
            for (size_t i = 0; i< discipline->getComponentCount(); i++) {
                const auto& component = discipline->getComponent(i);
                file << component->getType() << std::endl;
                file << component->getHours() << std::endl;

                if (const auto* lecture = dynamic_cast<const Lecture::Lecture*>(component)) {
                    auto groups = lecture->getGroups();
                    file << groups.size() << std::endl;
                    for (const auto& group : groups) {
                        file << group << std::endl;
                    }
                    file << lecture->getAnnotation() << std::endl;

                    const auto& controls = lecture->getControlForm();
                    file << controls.size() << std::endl;
                    for (const auto& control : controls) {
                        file << static_cast<int>(control) << std::endl;
                    }
                } else if (const auto* seminar = dynamic_cast<const Seminars::Seminar*>(component)) {
                    const auto& date = seminar->getStartDate();
                    file << std::format("{}\n{}\n{}\n", date.day, date.month, date.year);

                    auto controls = seminar->getMiddleControlForm();
                    file << controls.size() << std::endl;
                    for (const auto& control : controls) {
                        file << static_cast<int>(control) << std::endl;
                    }

                } else if (const auto* labs = dynamic_cast<const Labki::Labs*>(component)) {

                    const auto& date = labs->getStartDate();
                    file << std::format("{}\n{}\n{}\n{}\n{}\n", labs->getDuration(), date.day, date.month, date.year, labs->getCountLabs());
                    const auto& labsDescription = labs->getLabsDescription();
                    for (const auto& lab : labsDescription) {
                        file << lab.getIndexLab() << std::endl;
                        file << lab.getCapacity() << std::endl;
                    }
                }
                file << "---END COMPONENT---" << std::endl;
            }
            file << "===END DISCIPLINE===" << std::endl;
        }
        std::cout << std::format("Educational plan saved to {}", filename) << std::endl;
        return true;
    }





    bool job_with_file::loadFromFile(sclHashTable::HashTable& table, std::string_view filename) {
    std::ifstream file(filename.data());
    if (!file) {
        throw std::runtime_error(std::format("Cannot open file '{}' for reading", filename));
    }
    table.clearTable();

    size_t disciplineCount;
    file >> disciplineCount;
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    for (size_t i = 0; i < disciplineCount; ++i) {
        std::string name, cipher;
        std::getline(file, name);
        std::getline(file, cipher);
        std::vector<Components::Component*> components;
        size_t componentCount;
        file >> componentCount;
        file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        for (size_t j = 0; j < componentCount; ++j) {
            std::string componentType;
            std::getline(file, componentType);

            int hours;
            file >> hours;
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (componentType == "Lecture") {
                size_t groupCount;
                file >> groupCount;
                file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                std::set<std::string> groups;
                for (size_t k = 0; k < groupCount; ++k) {
                    std::string group;
                    std::getline(file, group);
                    groups.insert(group);
                }
                std::string annotation;
                std::getline(file, annotation);
                auto lecture = new Lecture::Lecture(hours, groups, annotation);

                size_t controlsCount;
                file >> controlsCount;
                file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                for (size_t k = 0; k<controlsCount; ++k) {
                    int controlType;
                    file >> controlType;
                    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    lecture->addControlForm(static_cast<Components::ControlForms>(controlType));
                }
                components.push_back(lecture);
            }
            else if (componentType == "Seminar") {
                int day, month, year;
                file >> day >> month >> year;
                file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                auto seminar = new Seminars::Seminar(hours, day, month, year);

                size_t controlCount;
                file >> controlCount;
                file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                for (size_t k = 0; k < controlCount; ++k) {
                    int controlType;
                    file >> controlType;
                    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    seminar->addMiddleControl(static_cast<Components::ControlForms>(controlType));
                }

                components.push_back(seminar);
            }
            else if (componentType == "Labs") {
                int duration, day, month, year, countLabs;
                file >> duration >> day >> month >> year >> countLabs;
                file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::vector<Labki::LabsDescription> labs_descriptions;
                for (int k = 0; k < countLabs; ++k) {
                    std::string index;
                    std::getline(file, index);
                    if (index.empty()) {
                        std::getline(file, index);
                    }
                    int capacity;
                    file >> capacity;
                    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    labs_descriptions.emplace_back(index, capacity);

                }
                try {
                    components.push_back(new Labki::Labs(hours, duration, day, month, year, labs_descriptions));
                } catch (const std::exception& e) {
                    throw std::runtime_error(e.what());
                }

            }
            std::string componentEnd;
            std::getline(file, componentEnd);
        }
        std::string disciplineEnd;
        std::getline(file, disciplineEnd);

        try {

            auto discipline = std::make_unique<Discipline::Discipline>(name, cipher, components);
            table.addDiscipline(std::move(discipline));
            std::cout << "Successfully loaded file " << std::endl;

        } catch (const std::exception& e) {
            throw std::runtime_error(e.what());
            for (auto* comp : components) {
                delete comp;
            }
        }
    }

    std::cout << std::format("Educational plan loaded from {}", filename) << std::endl;
    return true;
}
}