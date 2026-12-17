#include "services.h"

#include <algorithm>
#include <iterator>
#include <numeric>
#include <stdexcept>
#include <utility>

CommandService::CommandService(Department& department)
    : department_(department) {}

void CommandService::addTeacher(int id, const std::string& name) {
    if (id <= 0 || name.empty()) {
        throw std::invalid_argument("Неверные данные преподавателя");
    }
    department_.addTeacher({id, name});
}

void CommandService::updateTeacher(int id, const std::string& name) {
    if (id <= 0 || name.empty()) {
        throw std::invalid_argument("Неверные данные преподавателя");
    }
    department_.updateTeacher({id, name});
}

void CommandService::removeTeacher(int id) {
    for (const Workload* workload : department_.workloads()) {
        if (workload->getTeacherId() == id) {
            throw std::invalid_argument("Нельзя удалить преподавателя, у которого есть нагрузки");
        }
    }

    department_.removeTeacher(id);
}

void CommandService::addDiscipline(int id, const std::string& name) {
    if (id <= 0 || name.empty()) {
        throw std::invalid_argument("Неверные данные дисциплины");
    }
    department_.addDiscipline({id, name});
}

void CommandService::updateDiscipline(int id, const std::string& name) {
    if (id <= 0 || name.empty()) {
        throw std::invalid_argument("Неверные данные дисциплины");
    }
    department_.updateDiscipline({id, name});
}

void CommandService::removeDiscipline(int id) {
    for (const Workload* workload : department_.workloads()) {
        if (workload->getDisciplineId() == id) {
            throw std::invalid_argument("Нельзя удалить дисциплину, для которой есть нагрузки");
        }
    }

    department_.removeDiscipline(id);
}

void CommandService::checkWorkload(const Workload* workload) const {
    if (workload == nullptr) {
        throw std::invalid_argument("Нагрузка не указана");
    }

    if (!department_.teachers().contains(workload->getTeacherId())) {
        throw std::invalid_argument("Преподаватель не найден");
    }

    if (!department_.disciplines().contains(workload->getDisciplineId())) {
        throw std::invalid_argument("Дисциплина не найдена");
    }
}

void CommandService::addWorkload(std::unique_ptr<Workload> workload) {
    checkWorkload(workload.get());
    department_.addWorkload(std::move(workload));
}

void CommandService::updateWorkload(std::unique_ptr<Workload> workload) {
    checkWorkload(workload.get());
    department_.updateWorkload(std::move(workload));
}

void CommandService::removeWorkload(int id) {
    department_.removeWorkload(id);
}

std::size_t CommandService::removeByCriterion(const Criterion& criterion) {
    return department_.removeWorkloadsIf(
        [&criterion](const Workload& workload) {
            return criterion.matches(workload);
        });
}

QueryService::QueryService(const Department& department)
    : department_(department) {}

const Teacher* QueryService::findTeacher(int id) const {
    auto it = department_.teachers().find(id);

    if (it == department_.teachers().end()) {
        return nullptr;
    }

    return &it->second;
}

const Discipline* QueryService::findDiscipline(int id) const {
    auto it = department_.disciplines().find(id);

    if (it == department_.disciplines().end()) {
        return nullptr;
    }

    return &it->second;
}

const Workload* QueryService::findWorkload(int id) const {
    auto workloads = department_.workloads();

    auto it = std::find_if(workloads.begin(), workloads.end(),
        [id](const Workload* workload) {
            return workload->getId() == id;
        });

    if (it == workloads.end()) {
        return nullptr;
    }

    return *it;
}

const std::map<int, Teacher>& QueryService::allTeachers() const {
    return department_.teachers();
}

const std::map<int, Discipline>& QueryService::allDisciplines() const {
    return department_.disciplines();
}

std::vector<const Workload*> QueryService::allWorkloads() const {
    return department_.workloads();
}

std::vector<const Workload*> QueryService::search(const Criterion& criterion) const {
    auto workloads = department_.workloads();
    std::vector<const Workload*> result;

    std::copy_if(workloads.begin(), workloads.end(), std::back_inserter(result),
        [&criterion](const Workload* workload) {
            return criterion.matches(*workload);
        });

    return result;
}

std::size_t QueryService::count(const Criterion& criterion) const {
    auto workloads = department_.workloads();

    return std::count_if(workloads.begin(), workloads.end(),
        [&criterion](const Workload* workload) {
            return criterion.matches(*workload);
        });
}

long long QueryService::sumHours() const {
    auto workloads = department_.workloads();

    return std::accumulate(workloads.begin(), workloads.end(), 0LL,
        [](long long sum, const Workload* workload) {
            return sum + workload->getHours();
        });
}

double QueryService::averageHours() const {
    auto workloads = department_.workloads();

    if (workloads.empty()) {
        return 0.0;
    }

    return static_cast<double>(sumHours()) / workloads.size();
}

std::vector<const Workload*> QueryService::topN(int n) const {
    if (n < 0) {
        throw std::invalid_argument("Количество записей не может быть отрицательным");
    }

    auto workloads = department_.workloads();

    std::sort(workloads.begin(), workloads.end(),
        [](const Workload* a, const Workload* b) {
            if (a->getHours() == b->getHours()) {
                return a->getId() < b->getId();
            }
            return a->getHours() > b->getHours();
        });

    if (static_cast<std::size_t>(n) < workloads.size()) {
        workloads.resize(n);
    }

    return workloads;
}
