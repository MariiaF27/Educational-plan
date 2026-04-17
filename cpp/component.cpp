//
// Created by user on 22.11.2025.
//

#include "../include/component.h"

namespace Components {
    void Component::setHours(int hours) {
        this->hours = hours;
        validateBase();
    }

    std::string ControlFormToString(const ControlForms& form) {
        switch (form) {
            case ControlForms::EXAM : return "Exam";
            case ControlForms::KR : return "KR";
            case ControlForms::ZACHET : return "Zachet";
            case ControlForms::DZ : return "DZ";
            default : return "Unknown";
        }
    }

}