
#include "../include/seminar.h"
#include <string>
#include"../include/component.h"
#include<iostream>
#include<algorithm>


namespace Seminars {
    Seminar::Seminar(const int hours, const int d, const int m, const int y, const std::vector<Components::ControlForms>& controlForm)
                : Component(hours), start_date(d, m, y), middle_controlForm(controlForm) {

    }

    void Seminar::setStartDate(const Components::Date& date) {
        start_date = date;
        validate();
    }

    void Seminar::addMiddleControl(const Components::ControlForms& control) {
        middle_controlForm.push_back(control);
        validate();
    }

    void Seminar::delMiddleControl(const Components::ControlForms& control) {
        middle_controlForm.erase(std::remove(middle_controlForm.begin(), middle_controlForm.end(), control),
                                 middle_controlForm.end());
        validate();
    }

    void Seminar::show() const {
        std::cout << "Type: " << getType() << std::endl;
        std::cout << "Hours: " << getHours() << std::endl;
        std::cout << "Start day: ";
        start_date.print();
        std::cout << std::endl << "Middle control forms: ";
        for (const auto & form : middle_controlForm) {
            std::cout << Components::ControlFormToString(form) << " ";
        }
    }

    void Seminar::validate() {
        //if (middle_controlForm.empty()) throw std::invalid_argument("Middle control forms must not be empty");

    }


}