//
// Created by user on 22.11.2025.
//

#include "../include/discipline.h"

namespace Discipline {
    Discipline::Discipline(std::string name, std::string chipher, std::vector<Components::Component*> components){

        if (name.empty()) throw std::invalid_argument("Name cannot be empty");
        if (chipher.empty()) throw std::invalid_argument("Chipher cannot be empty");

        this->name = std::move(name);
        this->chipher = std::move(chipher);
        this->components = std::move(components);
        validate();
    }
    Discipline::~Discipline() {
        for (const auto& component : components) {
            delete component;
        }
    }

    const std::string& Discipline::getName() const {
        return name;
    }
    const std::string &Discipline::getChipher() const {
        return chipher;
    }

    void Discipline::setName(const std::string &name) {
        this->name = name;
        validate();
    }

    void Discipline::setChipher(const std::string &chipher) {
        this->chipher = chipher;
        validate();
    }

    void Discipline::removeComponent(size_t index) {
        if (index >= components.size()) throw std::out_of_range("Index is out of range");
        //delete components[index];
        components.erase(components.begin() + index);
        validate();
    }

    void Discipline::addComponent(Components::Component* comp) {
        if(components.size() >= 3) throw std::out_of_range("Discipline can have only 3 components");
        components.push_back(comp);
        validate();
    }

    void Discipline::clearComponents() {
        for (const auto& component : components) {
            delete component;
        }
        components.clear();
    }

    void Discipline::show() const {
        std::cout << "Discipline name: " << getName() << std::endl;
        std::cout << "Chipher: " << getChipher() << std::endl;
        std::cout << "Components: " << std::endl;
        for (const auto& component : components) {
            component->show();
            std::cout << "----------------\n\n";
        }
        std::cout << "Total hours: " << calculateTotalHours() << std::endl;
    }

    Components::Component* Discipline::getComponent(size_t index) const {
        if (index>=components.size()) throw std::out_of_range("Index if out of range");
        return components[index];
    }

    size_t Discipline::getComponentCount() const {
        return components.size();
    }

    int Discipline::calculateTotalHours() const {
        int totalHours = 0;
        for (const auto& component : components) {
            totalHours += component->getHours();
        }
        return totalHours;
    }

    void Discipline::validate() const {
        if (name.empty()) throw std::invalid_argument("Name cannot be empty");
        if (chipher.empty()) throw std::invalid_argument("Chipher cannot be empty");
        if (components.size()>3) throw std::invalid_argument("Components cannot be more than 3 components");
        for (const auto& component : components) {
            if (component == nullptr) throw std::invalid_argument("Component cannot be null");
        }
    }



}