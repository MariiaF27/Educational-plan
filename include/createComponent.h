//
// Created by user on 28.11.2025.
//

#ifndef EDUCATIONALSYSTEM_CREATECOMPONENT_H
#define EDUCATIONALSYSTEM_CREATECOMPONENT_H

#include "component.h"
#include <memory>
#include "discipline.h"
namespace CreateComponents {
    class createComponent {
    public:
        static std::unique_ptr<Components::Component> createLecture();
        static std::unique_ptr<Components::Component> createSeminar();
        static std::unique_ptr<Components::Component> createLabs();
    private:
        createComponent() = default;
    };
}
#endif //EDUCATIONALSYSTEM_CREATECOMPONENT_H