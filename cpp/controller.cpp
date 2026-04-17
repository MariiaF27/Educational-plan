//
// Created by user on 17.12.2025.
//
#include "../include/controller.h"
#include<iostream>


// 1. Все вспомогательные функции остаются как были
std::unique_ptr<Discipline::Discipline> EducationalPlanController::createDiscipline() {
    std::cout << "\n--- Creating Discipline ---\n";
    std::string name, chipher;
    std::cin.ignore();
    std::cout << "Enter name: ";
    std::getline(std::cin, name);
    std::cout << "Enter chipher: ";
    std::getline(std::cin, chipher);

    std::vector<Components::Component*> components;
    return std::make_unique<Discipline::Discipline>(name, chipher, components);
}

void EducationalPlanController::runBenchmark() {
    std::vector<int> sizes = {10, 100, 500, 1000, 3000, 5000, 10000, 25000, 50000, 100000, 200000, 500000, 1000000};
    std::cout << "Size,Single (ms),Threads 1 (ms),Threads 2 (ms),Threads 4 (ms),Threads 8 (ms)\n";

    for (int size : sizes) {
        sclHashTable::HashTable table;
        std::set<std::string> groups = {"GROUP1"};
        for (int i = 0; i < size; ++i) {
            std::vector<Components::Component*> comps;
            comps.push_back(new Lecture::Lecture(36, groups, "Lecture"));
            if (i % 2 == 0) comps.push_back(new Seminars::Seminar(18, 1, 10, 2025));
            if (i % 3 == 0) comps.push_back(new Labki::Labs(24, 4, 10, 10, 2025, {{"LAB1", 20}}));

            auto disc = std::make_unique<Discipline::Discipline>(
                "Course " + std::to_string(i), "CODE" + std::to_string(i), comps);
            table.addDiscipline(std::move(disc));
        }

        auto start = std::chrono::high_resolution_clock::now();
        table.calculatePercentagesSingleThread();
        auto end = std::chrono::high_resolution_clock::now();
        double single_ms = std::chrono::duration<double, std::milli>(end - start).count();

        std::vector<int> thread_counts = {1, 2, 4, 8};
        std::vector<double> multi_times(thread_counts.size());

        for (size_t i = 0; i < thread_counts.size(); ++i) {
            int threads = thread_counts[i];
            start = std::chrono::high_resolution_clock::now();
            table.calculatePercentagesMultithreaded(threads);
            end = std::chrono::high_resolution_clock::now();
            multi_times[i] = std::chrono::duration<double, std::milli>(end - start).count();
        }

        std::cout << size << "," << single_ms;
        for (double time : multi_times) {
            std::cout << "," << time;
        }
        std::cout << "\n";
    }
}

void EducationalPlanController::showTableMenu() {
    std::cout << "\n=====Educational plan menu=====\n" << std::endl;
    std::cout << "1.Add discipline to table\n";
    std::cout << "2.Remove discipline from table by chipher\n";
    std::cout << "3.Show educational plan\n";
    std::cout << "4.Show detailed educational plan\n";
    std::cout << "5.Find and manage discipline\n";
    std::cout << "6.Manage specific discipline\n";
    std::cout << "7.Clear all discipline\n";
    std::cout << "8.Save to file\n";
    std::cout << "9.Load from file\n";
    std::cout << "10. Calculate percentages (single thread)\n";
    std::cout << "11. Calculate percentages (multithreaded)\n";
    std::cout << "12. Benchmark calculation\n";
    std::cout << "0.Exit\n";
    std::cout << "Choice: ";
}

void EducationalPlanController::showComponentMenu() {
    std::cout << "\n=== Discipline Menu ===\n";
    std::cout << "1. Back to main menu\n";
    std::cout << "2. Show components of discipline\n";
    std::cout << "3. Add component to discipline\n";
    std::cout << "4. Remove component from discipline\n";
    std::cout << "5. Show discipline info\n";
    std::cout << "6. Show total hours\n";
    std::cout << "7. Modify discipline properties\n";
    std::cout << "8. Clear discipline\n";
    std::cout << "Choice: ";
}

void EducationalPlanController::showAddComponentMenu() {
    std::cout << "\n--- Add Component ---\n";
    std::cout << "1. Add Lecture\n";
    std::cout << "2. Add Seminar\n";
    std::cout << "3. Add Labs\n";
    std::cout << "0. Back\n";
    std::cout << "Choice: ";
}

void EducationalPlanController::manageDiscipline(Discipline::Discipline* discipline) {
    if (!discipline) return;
    int choice;

    do {
        showComponentMenu();
        choice = InputUtils::readValue<int>("Choice: ", 0, 12);

        switch (choice) {
            case 1: {
                std::cout << "Back to main menu...\n";
                break;
            }

            case 2: {
                std::cout << std::format("\nComponents of {}: ", discipline->getName()) << std::endl;
                for (size_t i = 0 ; i < discipline->getComponentCount(); ++i) {
                    const auto* component = discipline->getComponent(i);
                    std::cout << std::format(" {}. {}: {} hours\n", i+1, component->getType(), component->getHours()) << std::endl;
                }
                break;
            }

            case 3: {
                int compChoice;
                 do {
                    showAddComponentMenu();
                    std::cin >> compChoice;

                    try {
                        switch (compChoice) {
                            case 1: {
                                auto lecture = CreateComponents::createComponent::createLecture();
                                discipline->addComponent(lecture.release());
                                std::cout << "Lecture added successfully!\n";
                                break;
                            }
                            case 2: {
                                auto seminar = CreateComponents::createComponent::createSeminar();
                                discipline->addComponent(seminar.release());
                                std::cout << "Seminar added successfully!\n";
                                break;
                            }
                            case 3: {
                                auto lab = CreateComponents::createComponent::createLabs();
                                discipline->addComponent(lab.release());
                                std::cout << "Labs added successfully!\n";
                                break;
                            }
                            case 0: {
                                std::cout << "Returning to menu...\n";
                                break;
                            }
                            default:
                                std::cout << "Invalid choice!\n";
                        }
                    } catch (const std::exception& e) {
                        std::cout << "Error adding component: " << e.what() << std::endl;
                    }

                } while (compChoice != 0);
                break;
            }

            case 4: {
                if (discipline->getComponentCount() == 0) {
                    std::cout << "No components to remove!\n";
                    break;
                }

                std::cout << "\nCurrent components:\n";
                for (size_t i = 0; i < discipline->getComponentCount(); ++i) {
                    std::cout << std::format(" {}. {}: {} hours", i+1, discipline->getComponent(i)->getType(), discipline->getComponent(i)->getHours()) << std::endl;
                }

                size_t index = InputUtils::readValue<size_t>("Enter component index to remove: ", 1, discipline->getComponentCount()) - 1;

                try {
                    discipline->removeComponent(index);
                    std::cout << "Component removed successfully!\n";
                } catch (const std::out_of_range& e) {
                    std::cout << "Error: " << e.what() << std::endl;
                }
                break;
            }

            case 5: {
                std::cout << "\n--- Discipline Information ---\n";
                discipline->show();
                break;
            }

            case 6: {
                std::cout << "Total hours: " << discipline->calculateTotalHours() << std::endl;
                break;
            }

            case 7: {
                int modifyChoice;
                std::cout << "\n--- Modify Discipline ---\n";
                std::cout << "1. Change name\n";
                std::cout << "2. Change cipher\n";
                std::cout << "0. Back\n";
                std::cout << "Choice: ";
                std::cin >> modifyChoice;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                switch (modifyChoice) {
                    case 1: {
                        std::string newName;
                        std::cin.ignore();
                        std::cout << "Enter new name: ";
                        std::getline(std::cin, newName);
                        try {
                            discipline->setName(newName);
                            std::cout << "Name updated successfully!\n";
                        } catch (const std::exception& e) {
                            std::cout << std::format("Error: {}", e.what());
                        }
                        break;
                    }
                    case 2: {
                        std::string newCipher;
                        std::cin.ignore();
                        std::cout << "Enter new cipher: ";
                        std::getline(std::cin, newCipher);
                        try {
                            discipline->setChipher(newCipher);
                            std::cout << "Cipher updated successfully!\n";
                        } catch (const std::exception& e) {
                            std::cout << std::format("Error: {}", e.what());
                        }
                        break;
                    }
                    case 0:
                        break;
                    default:
                        std::cout << "Invalid choice!\n";
                }
                break;
            }

            case 8: {
                discipline->clearComponents();
                std::cout << "All components cleared!\n";
                break;
            }
            default:
                std::cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 1);
}

// 2. Главный метод run() - сюда переносим switch-case из main()
void EducationalPlanController::run() {
    int choice;
    do {
        showTableMenu();
        choice = InputUtils::readValue<int>("Choice: ", 0, 12);
        switch (choice) {
            case 1: {
                try {
                    auto newDiscipline = createDiscipline();
                    std::string newDisciplineName = newDiscipline->getName();
                    char addComponents;
                    std::cout << "Add components now?(y/n)";
                    std::cin >> addComponents;
                    if (addComponents == 'y' || addComponents == 'Y') {
                        manageDiscipline(newDiscipline.get());
                    }
                    educational_plan_table.addDiscipline(std::move(newDiscipline));
                    std::cout << std::format("Discipline '{}' added", newDisciplineName);
                }catch (const std::exception& e) {
                    std::cout << std::format("Error: {}", e.what());
                }
                break;
            }
            case 2: {
                std::string chipher;
                std::cin.ignore();
                std::cout << "Enter chipher: ";
                std::getline(std::cin, chipher);
                if (educational_plan_table.removeDiscipline(chipher)) {
                    std::cout << std::format("Discipline '{}' removed", chipher);
                } else {
                    std::cout << std::format("Error: Discipline {} not found", chipher);
                }
                break;
            }
            case 3: {
                educational_plan_table.showEducationalPlan();
                break;
            }
            case 4: {
                educational_plan_table.showDetailed();
                break;
            }
            case 5: {
                std::string chipher;
                std::cin.ignore();
                std::cout << "Enter chipher to find: ";
                std::getline(std::cin, chipher);

                if (auto found = educational_plan_table.getDiscipline(chipher)) {
                    std::cout << std::format("Discipline '{}' found", found->getName());
                } else {
                    std::cout << std::format("Discipline '{}' not found", chipher);
                }
                break;
            }
            case 6: {
                if (educational_plan_table.empty()) {
                    std::cout << "Educational plan is empty!\n";
                    break;
                }
                auto disciplines = educational_plan_table.getAllDisciplines();
                std::cout << "\nAvailable discipline:\n";
                size_t index = 1;
                for (auto* disc : disciplines) {
                    std::cout << std::format(" {}. {}: ({} hours)", index++, disc->getName(), disc->getChipher());
                }
                size_t t_choice = InputUtils::readValue<size_t>("Select discipline (number): ", 1, disciplines.size());
                if (t_choice > 0 && t_choice <= disciplines.size()) {
                    manageDiscipline(disciplines[t_choice - 1]);
                } else {
                    std::cout << "Invalid selection!\n";
                }
                break;
            }
            case 7: {
                educational_plan_table.clearTable();
                std::cout << "All discipline cleared!\n";
                break;
            }
            case 8: {
                std::string filename;
                std::cout << "Enter filename to save: ";
                std::cin.ignore();
                std::getline(std::cin, filename);
                try {
                    if (educational_plan_table.empty()) {
                        std::cout << "Educational plan is empty! Norting to save.\n";
                    } else if (JobWithFile::job_with_file::saveToFile(educational_plan_table, filename)){
                        std::cout << std::format("Data saved to file '{}' successfully!\nSaved {} disciplines!\n", filename, educational_plan_table.size());
                    }
                } catch (const std::exception& e) {
                    std::cout << std::format("Error: {}", e.what());
                }
                break;
            }
            case 9: {
                std::string filename;
                std::cout << "Enter filename to load: ";
                std::cin.ignore();
                std::getline(std::cin, filename);
                try {
                    if (JobWithFile::job_with_file::loadFromFile(educational_plan_table, filename)) {
                        std::cout << "Data loaded successfully\n";
                        std::cout << std::format("Loaded {} disciplines\n", educational_plan_table.size());
                    }
                } catch (const std::exception& e) {
                    std::cout << std::format("Error loading file: {}", e.what());
                }
                break;
            }
            case 10: {
                educational_plan_table.calculatePercentagesSingleThread();
                break;
            }
            case 11: {
                int thread_count = InputUtils::readValue<int>("Enter number of threads (0 for auto): ", 0, 64);
                educational_plan_table.calculatePercentagesMultithreaded(thread_count);
                break;
            }
            case 12: {
                runBenchmark();
                break;
            }
            case 0: {
                std::cout << "Exiting...\n";
                break;
            }
            default: {
                std::cout << "Invalid choice!\n";
            }
        }
    } while (choice !=0);
}