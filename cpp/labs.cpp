//
// Created by user on 22.11.2025.
//

//
// Created by user on 11.11.2025.
//


#include "../include/labs.h"
#include"../include/component.h"
#include <vector>

namespace Labki {

    LabsDescription::LabsDescription() : indexLab(""), capacity(0) {}

    LabsDescription::LabsDescription(std::string indexLab, int capacity)
        : indexLab(std::move(indexLab)), capacity(capacity) {
        if (capacity <= 0) throw std::invalid_argument("capacity must be positive");
    }

    void LabsDescription::setIndexLab(std::string in) {
        indexLab = std::move(in);
    }

    void LabsDescription::setCapacity(const int cap) {
        if (cap <= 0) throw std::invalid_argument("capacity must be positive");
        capacity = cap;
    }

    Labs::Labs(int hours, int duration, int d, int m, int y, const std::vector<LabsDescription> &labs_descriptions)
        : Component(hours), duration(duration), startDate(d, m, y), countLabs_(static_cast<int>(labs_descriptions.size())), labs(labs_descriptions) {
        if (labs_descriptions.empty() || labs_descriptions.size() >2 ) throw std::invalid_argument("Labs must have 1 or 2 to descriptions");
        for (const auto& desc : labs_descriptions) {
            if (desc.getCapacity()<=0) throw std::invalid_argument("capacity must be positive");
        }
        validate();
    }


    void Labs::inputLabsDescription() {
        std::cout << "Enter Labs Description: ";
        for (int i = 0; i< countLabs_; ++i) {
            std::cout << std::format("Lab {}:\n", i+1) << std::endl;

            std::string index;
            std::getline(std::cin, index);
            std::cout << std::endl;

            int capacity = 0;
            std::cout << "Enter capacity: ";
            std::cin >> capacity;

            labs.emplace_back(index, capacity);
        }
    }

    void Labs::showLabsDescription() const {
        if (labs.empty()) throw std::invalid_argument("empty labs description");

        std::cout << "Labs Description" << std::endl;
        for (const auto& elem : labs) {
            std::cout << std::format("Index: {}, Capacity: {}", elem.getIndexLab(), elem.getCapacity()) << std::endl;
        }
    }

    void Labs::addLabsDescription(const  LabsDescription& desc) {
        labs.push_back(desc);
    }

    void Labs::validate() {
        if (duration<0) throw std::invalid_argument("duration must be positive");
    }

    void Labs::show() const {
        std::cout << "Type: " << getType() << std::endl;
        std::cout << "Hours: " << getHours() << std::endl;
        std::cout << "Duration: " << getDuration() << std::endl;
        std::cout << "Start date: ";
        getStartDate().print();
        std::cout << "\nCountLabs: " << getCountLabs() << std::endl;
        showLabsDescription();
    }


}

