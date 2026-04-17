//
// Created by user on 22.11.2025.
//

#include "../include/lecture.h"


#include <iostream>

namespace Lecture {
    Lecture::Lecture(const int hours, const std::set<std::string>& groups, std::string annotation) // Components::ControlForms form)
        : Component(hours), groups(groups), annotation(std::move(annotation)) {
      //  addControlForm(form);
        validate();
    }

    void Lecture::setGroups(const std::set<std::string> &groups) {
        if (groups.empty()) {
            throw std::invalid_argument("Groups cannot be empty");
        }
        this->groups = groups;
    }

    void Lecture::setAnnotation(std::string annotation) {
        if (annotation.empty()) throw std::invalid_argument("Annotation cannot be empty");
        this->annotation = std::move(annotation);
    }

    void Lecture::addControlForm(const Components::ControlForms &form) {
        controlForm.insert(form);
    }

    void Lecture::removeControlForm(const Components::ControlForms& form) {
        controlForm.erase(form);
    }

    void Lecture::show() const {
        std::cout << "Type: " << getType() << std::endl;
        std::cout << "Hours: " << getHours() << std::endl;
        std::cout << "Groups: ";
        for (const auto& group : groups) {
            std::cout << group << " ";
        }
        std::cout << std::endl << "Annotation: " << annotation << std::endl;
        std::cout << "ControlForms: ";
        for (const auto& form : controlForm) {
            std::cout << ControlFormToString(form) << " ";
        }
        std::cout << std::endl;
    }

    void Lecture::validate() {
        if (groups.empty()) throw std::invalid_argument("Groups is empty");
        if (annotation.empty()) throw std::invalid_argument("Annotation is empty");
      //  if (controlForm.empty()) throw std::invalid_argument("ControlForm is empty");

    }


}