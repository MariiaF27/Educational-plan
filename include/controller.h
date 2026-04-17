#pragma once

#include <iostream>
#include <limits>
#include <vector>
#include <set>
#include <memory>
#include <stdexcept>
#include <format>
#include <chrono>

#include "../include/discipline.h"
#include "../include/lecture.h"
#include "../include/seminar.h"
#include "../include/labs.h"
#include "../include/sclHashTable.h"
#include "../include/createComponent.h"
#include "../include/job_with_file.h"
#include "../include/input_utils.h"


class EducationalPlanController {
private:
    sclHashTable::HashTable educational_plan_table;

    // Вспомогательные методы из старого main.cpp
    std::unique_ptr<Discipline::Discipline> createDiscipline();
    void runBenchmark();
    void showTableMenu();
    void showComponentMenu();
    void showAddComponentMenu();
    void manageDiscipline(Discipline::Discipline* discipline);

public:
    // Главный метод запуска приложения
    void run();
};