//
// Created by user on 28.11.2025.
//

#ifndef EDUCATIONALSYSTEM_JOB_WITH_FILE_H
#define EDUCATIONALSYSTEM_JOB_WITH_FILE_H

#include "sclHashTable.h"

namespace JobWithFile {
    class job_with_file {
    public:
        static bool saveToFile(const sclHashTable::HashTable& table, std::string_view filename);

        static bool loadFromFile(sclHashTable::HashTable& table, std::string_view filename);
        private:
        job_with_file() = default;
    };
}

#endif //EDUCATIONALSYSTEM_JOB_WITH_FILE_H