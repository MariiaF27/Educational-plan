//
// Created by user on 23.11.2025.
//

#include "../include/sclHashTable.h"
#include "../include/my_unordered_map.h"
#include <atomic>
#include<thread>
#include <chrono>
//#include "../include/labs.h"
//#include "../include/lecture.h"
//#include "../include/seminar.h"


namespace sclHashTable {
    struct ComponentStats {
        std::atomic<int> lecture_hours{0};
        std::atomic<int> seminar_hours{0};
        std::atomic<int> lab_hours{0};

        void add(const Discipline::Discipline* disc) {
            for (size_t i = 0; i < disc->getComponentCount(); ++i) {
                auto* comp = disc->getComponent(i);
                int hours = comp->getHours();

                if (comp->getType() == "Lecture") {
                    lecture_hours += hours;
                } else if (comp->getType() == "Seminar") {
                    seminar_hours += hours;
                } else if (comp->getType() == "Labs") {
                    lab_hours += hours;
                }
            }
        }
        void print_percentages() const {
            int total = lecture_hours + seminar_hours + lab_hours;
            if (total == 0) {
                std::cout << "No hours to calculate percentages.\n";
                return;
            }

            std::cout << "\n=== Percentage Distribution ===\n";
            std::cout << "Lectures: " << (100.0 * lecture_hours / total) << "%\n";
            std::cout << "Seminars: " << (100.0 * seminar_hours / total) << "%\n";
            std::cout << "Labs: " << (100.0 * lab_hours / total) << "%\n";
        }
    };
void HashTable::calculatePercentagesSingleThread() {
    if (empty()) {
        std::cout << "Educational plan is empty!\n";
        return;
    }

    auto start_time = std::chrono::high_resolution_clock::now();

    ComponentStats stats;  // локальная структура для накопления

    // Обычный проход по всем дисциплинам (forward iterator)
    for (auto it = educational_plan.begin(); it != educational_plan.end(); ++it) {
        stats.add(it->second.get());
    }

    stats.print_percentages();

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    std::cout << "Single thread time: " << duration.count() << " ms" << std::endl;
}

void HashTable::calculatePercentagesMultithreaded(int thread_count) {
    if (empty()) {
        std::cout << "Educational plan is empty!\n";
        return;
    }

    if (thread_count <= 0) {
        thread_count = static_cast<int>(std::thread::hardware_concurrency());
    }
    if (thread_count <= 0) {
        thread_count = 4; // fallback
    }

    auto start_time = std::chrono::high_resolution_clock::now();

    ComponentStats total_stats;  // глобальный аккумулятор с atomic
    std::vector<std::thread> threads;

    // Запускаем потоки
    for (int i = 0; i < thread_count; ++i) {
        threads.emplace_back([i, thread_count, this, &total_stats]() {
            auto [chunk_begin, chunk_end] = educational_plan.get_chunk(thread_count, i);

            for (auto it = chunk_begin; it != chunk_end; ++it) {
                total_stats.add(it->second.get());
            }
        });
    }

    // Ждём завершения всех потоков
    for (auto& t : threads) {
        t.join();
    }

    total_stats.print_percentages();

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    std::cout << "Multithread time (" << thread_count << " threads): " << duration.count() << " ms" << std::endl;
}

    void HashTable::addDiscipline(std::unique_ptr<Discipline::Discipline> discipline) {
        if (!discipline) throw std::invalid_argument("Invalid Discipline");

        std::string chipher = discipline->getChipher();

        if (educational_plan.contains(chipher)) {
            throw std::invalid_argument(std::format("Discipline with chipher: '{}' already exists", chipher));
        }
        educational_plan.emplace(std::move(chipher), std::move(discipline));
    }

    Discipline::Discipline* HashTable::getDiscipline(const std::string& chipher) {
        auto result = educational_plan.find(chipher);
        if (result != educational_plan.end()) return result->second.get();
        return nullptr;
    }

    bool HashTable::removeDiscipline(const std::string &chipher) {
        return educational_plan.erase(chipher);
    }

    void HashTable::showEducationalPlan() const {
        std::cout << "\n--- Educational Plan ---\n";
        if (empty()) {
            std::cout << "Educational plan is empty!" << std::endl;
            return;
        }
        std::cout << "Count of disciplines: " << educational_plan.size() << std::endl;
        std::cout << "Bucket count: " << educational_plan.bucket_count() << std::endl;
        std::cout << "Load factors: " << educational_plan.load_factor() << std::endl;
        for (const auto& it : educational_plan) {
            std::cout << "  - " << it.first << ": " << it.second->getName() << std::endl;
        }
    }

    void HashTable::showDetailed() const {
        std::cout << "\n----Detailed Educational Plan ---\n";
        if (empty()) {
            std::cout << "DEtailed plan is empty!" << std::endl;
            return;
        }
        for ( const auto& item : educational_plan) {
            std::cout << "\n----Discipline----" << std::endl;
            item.second->show();
            std::cout << "\n--------------------------\n" << std::endl;
        }
    }

    void HashTable::clearTable() {
        educational_plan.clear();
    }

    bool HashTable::empty() const {
        return educational_plan.empty();
    }

    MyContainers::vector<Discipline::Discipline*> HashTable::getAllDisciplines() const {
        MyContainers::vector<Discipline::Discipline*> result;
        for (const auto& pair : educational_plan) {
            result.push_back(pair.second.get());
        }
        return result;
    }

    bool HashTable::contains(const std::string& cipher) const {
        return educational_plan.contains(cipher);
    }

    // Получить количество дисциплин
    size_t HashTable::size() const {
        return educational_plan.size();
    }

}
