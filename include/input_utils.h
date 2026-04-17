//
// Created by user on 12.12.2025.
//

#ifndef EDUCATIONAL_SYSTEM_INPUT_UTILS_H
#define EDUCATIONAL_SYSTEM_INPUT_UTILS_H

#include <iostream>
#include <limits>
#include <string>

namespace InputUtils {
    template<typename T>
    T readValue(const std::string& prompt, T min = std::numeric_limits<T>::min(),
                T max = std::numeric_limits<T>::max()) {
        T value;
        while (true) {
            std::cout << prompt;
            std::cin >> value;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input! Please try again.\n";
            } else if (value < min || value > max) {
                std::cout << "Value must be between " << min << " and " << max << "!\n";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            } else {
                //std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
        }
    }
}

#endif //EDUCATIONAL_SYSTEM_INPUT_UTILS_H