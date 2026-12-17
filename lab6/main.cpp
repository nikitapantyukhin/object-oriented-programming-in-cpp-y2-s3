#include "services.h"

#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using WorkloadFactory = std::function<
    std::unique_ptr<Workload>(int, int, int, int)>;

using CriterionFactory = std::function<std::unique_ptr<Criterion>()>;

std::string readText(const std::string& prompt) {
    std::cout << prompt;
    std::string value;

    if (!std::getline(std::cin, value)) {
        throw std::runtime_error("Ввод завершён");
    }

    return value;
}

int readInt(const std::string& prompt) {
    std::istringstream input(readText(prompt));
    int value;
    char extra;

    if (!(input >> value) || (input >> extra)) {
        throw std::invalid_argument("Введите целое число");
    }

    return value;
}

std::unique_ptr<Workload> readWorkload(
    int id, const std::map<std::string, WorkloadFactory>& factories) {
    std::cout << "Доступные виды нагрузки:\n";
    for (const auto& entry : factories) {
        std::cout << entry.first << '\n';
    }

    std::string type = readText("Вид нагрузки: ");
    auto it = factories.find(type);

    if (it == factories.end()) {
        throw std::invalid_argument("Неизвестный вид нагрузки");
    }

    int teacherId = readInt("Идентификатор преподавателя: ");
    int disciplineId = readInt("Идентификатор дисциплины: ");
    int hours = readInt("Количество часов: ");

    return it->second(id, teacherId, disciplineId, hours);
}

std::unique_ptr<Criterion> readCriterion(
    const std::map<std::string, CriterionFactory>& factories) {
    std::cout << "Доступные критерии поиска:\n";
    for (const auto& entry : factories) {
        std::cout << entry.first << '\n';
    }

    std::string type = readText("Критерий: ");
    auto it = factories.find(type);

    if (it == factories.end()) {
        throw std::invalid_argument("Неизвестный критерий поиска");
    }

    return it->second();
}

void printWorkload(const Workload& workload) {
    std::cout << "Идентификатор: " << workload.getId()
              << ", преподаватель: " << workload.getTeacherId()
              << ", дисциплина: " << workload.getDisciplineId()
              << ", вид нагрузки: " << workload.type()
              << ", часы: " << workload.getHours()
              << ", приведённые часы: " << workload.weightedHours()
              << '\n';
}

void printWorkloads(const std::vector<const Workload*>& workloads) {
    if (workloads.empty()) {
        std::cout << "Нагрузок нет\n";
    }

    for (const Workload* workload : workloads) {
        printWorkload(*workload);
    }
}

void printMenu() {
    std::cout << "\nКафедра\n"
              << "1. Добавить преподавателя\n"
              << "2. Найти преподавателя\n"
              << "3. Изменить преподавателя\n"
              << "4. Удалить преподавателя\n"
              << "5. Вывести всех преподавателей\n"
              << "6. Добавить дисциплину\n"
              << "7. Найти дисциплину\n"
              << "8. Изменить дисциплину\n"
              << "9. Удалить дисциплину\n"
              << "10. Вывести все дисциплины\n"
              << "11. Добавить нагрузку\n"
              << "12. Найти нагрузку\n"
              << "13. Изменить нагрузку\n"
              << "14. Удалить нагрузку\n"
              << "15. Вывести все нагрузки\n"
              << "16. Найти нагрузки по критерию\n"
              << "17. Подсчитать нагрузки по критерию\n"
              << "18. Вычислить сумму и среднее количество часов\n"
              << "19. Вывести нагрузки с наибольшим количеством часов\n"
              << "20. Удалить нагрузки по критерию\n"
              << "0. Выход\n";
}

int main() {
    Department department;
    CommandService commands(department);
    QueryService queries(department);

    std::map<std::string, WorkloadFactory> workloadFactories;
    workloadFactories["Лекция"] = [](int id, int teacher, int discipline, int hours) {
        return std::make_unique<Lecture>(id, teacher, discipline, hours);
    };
    workloadFactories["Практика"] = [](int id, int teacher, int discipline, int hours) {
        return std::make_unique<Practice>(id, teacher, discipline, hours);
    };

    std::map<std::string, CriterionFactory> criterionFactories;
    criterionFactories["Часы"] = []() {
        return std::make_unique<HoursCriterion>(readInt("Минимальное количество часов: "));
    };
    criterionFactories["Дисциплина"] = []() {
        return std::make_unique<DisciplineCriterion>(readInt("Идентификатор дисциплины: "));
    };

    while (true) {
        printMenu();

        try {
            int choice = readInt("Выберите действие: ");

            switch (choice) {
                case 0:
                    return 0;

                case 1: {
                    int id = readInt("Идентификатор преподавателя: ");
                    std::string name = readText("ФИО: ");
                    commands.addTeacher(id, name);
                    break;
                }

                case 2: {
                    const Teacher* teacher = queries.findTeacher(readInt("Идентификатор преподавателя: "));
                    if (teacher == nullptr) {
                        std::cout << "Преподаватель не найден\n";
                    } else {
                        std::cout << teacher->id << " " << teacher->name << '\n';
                    }
                    break;
                }

                case 3: {
                    int id = readInt("Идентификатор преподавателя: ");
                    std::string name = readText("Новое ФИО: ");
                    commands.updateTeacher(id, name);
                    break;
                }

                case 4:
                    commands.removeTeacher(readInt("Идентификатор преподавателя: "));
                    break;

                case 5:
                    for (const auto& entry : queries.allTeachers()) {
                        std::cout << entry.first << " " << entry.second.name << '\n';
                    }
                    break;

                case 6: {
                    int id = readInt("Идентификатор дисциплины: ");
                    std::string name = readText("Название: ");
                    commands.addDiscipline(id, name);
                    break;
                }

                case 7: {
                    const Discipline* discipline =
                        queries.findDiscipline(readInt("Идентификатор дисциплины: "));
                    if (discipline == nullptr) {
                        std::cout << "Дисциплина не найдена\n";
                    } else {
                        std::cout << discipline->id << " " << discipline->name << '\n';
                    }
                    break;
                }

                case 8: {
                    int id = readInt("Идентификатор дисциплины: ");
                    std::string name = readText("Новое название: ");
                    commands.updateDiscipline(id, name);
                    break;
                }

                case 9:
                    commands.removeDiscipline(readInt("Идентификатор дисциплины: "));
                    break;

                case 10:
                    for (const auto& entry : queries.allDisciplines()) {
                        std::cout << entry.first << " " << entry.second.name << '\n';
                    }
                    break;

                case 11: {
                    int id = readInt("Идентификатор нагрузки: ");
                    commands.addWorkload(readWorkload(id, workloadFactories));
                    break;
                }

                case 12: {
                    const Workload* workload = queries.findWorkload(readInt("Идентификатор нагрузки: "));
                    if (workload == nullptr) {
                        std::cout << "Нагрузка не найдена\n";
                    } else {
                        printWorkload(*workload);
                    }
                    break;
                }

                case 13: {
                    int id = readInt("Идентификатор нагрузки: ");
                    commands.updateWorkload(readWorkload(id, workloadFactories));
                    break;
                }

                case 14:
                    commands.removeWorkload(readInt("Идентификатор нагрузки: "));
                    break;

                case 15:
                    printWorkloads(queries.allWorkloads());
                    break;

                case 16: {
                    auto criterion = readCriterion(criterionFactories);
                    printWorkloads(queries.search(*criterion));
                    break;
                }

                case 17: {
                    auto criterion = readCriterion(criterionFactories);
                    std::cout << "Количество: " << queries.count(*criterion) << '\n';
                    break;
                }

                case 18:
                    std::cout << "Сумма часов: " << queries.sumHours() << '\n';
                    std::cout << "Среднее количество часов: " << queries.averageHours() << '\n';
                    break;

                case 19:
                    printWorkloads(queries.topN(readInt("Количество записей: ")));
                    break;

                case 20: {
                    auto criterion = readCriterion(criterionFactories);
                    std::cout << "Удалено записей: "
                              << commands.removeByCriterion(*criterion) << '\n';
                    break;
                }

                default:
                    std::cout << "Неизвестное действие\n";
                    break;
            }
        } catch (const std::invalid_argument& e) {
            std::cout << "Ошибка: " << e.what() << '\n';
        } catch (const std::out_of_range& e) {
            std::cout << "Ошибка: " << e.what() << '\n';
        } catch (const std::exception&) {
            if (!std::cin) {
                return 0;
            }
            std::cout << "Ошибка при выполнении операции\n";
        }
    }
}
