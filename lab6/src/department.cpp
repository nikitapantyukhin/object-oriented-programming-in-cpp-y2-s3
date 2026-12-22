#include "department.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

const std::map<int, Teacher>& Department::teachers() const {
    return teachers_;
}

const std::map<int, Discipline>& Department::disciplines() const {
    return disciplines_;
}

std::vector<const Workload*> Department::workloads() const {
    std::vector<const Workload*> result;
    for (const auto& workload : workloads_) {
        result.push_back(workload.get());
    }
    return result;
}

void Department::addTeacher(const Teacher& teacher) {
    if (teacher.id <= 0 || teacher.name.empty()) {
        throw std::invalid_argument("Неверные данные преподавателя");
    }

    if (!teachers_.emplace(teacher.id, teacher).second) {
        throw std::invalid_argument("Преподаватель с таким идентификатором уже существует");
    }
}

void Department::updateTeacher(const Teacher& teacher) {
    if (teacher.id <= 0 || teacher.name.empty()) {
        throw std::invalid_argument("Неверные данные преподавателя");
    }

    auto it = teachers_.find(teacher.id);
    if (it == teachers_.end()) {
        throw std::out_of_range("Преподаватель не найден");
    }
    it->second = teacher;
}

void Department::removeTeacher(int id) {
    for (const auto& workload : workloads_) {
        if (workload->getTeacherId() == id) {
            throw std::invalid_argument("Нельзя удалить преподавателя, у которого есть нагрузки");
        }
    }

    if (teachers_.erase(id) == 0) {
        throw std::out_of_range("Преподаватель не найден");
    }
}

void Department::addDiscipline(const Discipline& discipline) {
    if (discipline.id <= 0 || discipline.name.empty()) {
        throw std::invalid_argument("Неверные данные дисциплины");
    }

    if (!disciplines_.emplace(discipline.id, discipline).second) {
        throw std::invalid_argument("Дисциплина с таким идентификатором уже существует");
    }
}

void Department::updateDiscipline(const Discipline& discipline) {
    if (discipline.id <= 0 || discipline.name.empty()) {
        throw std::invalid_argument("Неверные данные дисциплины");
    }

    auto it = disciplines_.find(discipline.id);
    if (it == disciplines_.end()) {
        throw std::out_of_range("Дисциплина не найдена");
    }
    it->second = discipline;
}

void Department::removeDiscipline(int id) {
    for (const auto& workload : workloads_) {
        if (workload->getDisciplineId() == id) {
            throw std::invalid_argument("Нельзя удалить дисциплину, для которой есть нагрузки");
        }
    }

    if (disciplines_.erase(id) == 0) {
        throw std::out_of_range("Дисциплина не найдена");
    }
}

void Department::checkWorkload(const Workload* workload) const {
    if (workload == nullptr) {
        throw std::invalid_argument("Нагрузка не указана");
    }

    if (!teachers_.contains(workload->getTeacherId())) {
        throw std::invalid_argument("Преподаватель не найден");
    }

    if (!disciplines_.contains(workload->getDisciplineId())) {
        throw std::invalid_argument("Дисциплина не найдена");
    }
}

void Department::addWorkload(std::unique_ptr<Workload> workload) {
    checkWorkload(workload.get());

    for (const auto& current : workloads_) {
        if (current->getId() == workload->getId()) {
            throw std::invalid_argument(
                "Нагрузка с таким идентификатором уже существует"
            );
        }
    }

    workloads_.push_back(std::move(workload));
}

void Department::updateWorkload(std::unique_ptr<Workload> workload) {
    checkWorkload(workload.get());

    for (auto& current : workloads_) {
        if (current->getId() == workload->getId()) {
            current = std::move(workload);
            return;
        }
    }

    throw std::out_of_range("Нагрузка не найдена");
}

void Department::removeWorkload(int id) {
    for (auto it = workloads_.begin(); it != workloads_.end(); ++it) {
        if ((*it)->getId() == id) {
            workloads_.erase(it);
            return;
        }
    }

    throw std::out_of_range("Нагрузка не найдена");
}

std::size_t Department::removeByCriterion(const Criterion& criterion) {
    std::size_t count = 0;

    auto it = workloads_.begin();

    while (it != workloads_.end()) {
        if (criterion.matches(**it)) {
            it = workloads_.erase(it);
            ++count;
        } else {
            ++it;
        }
    }

    return count;
}
