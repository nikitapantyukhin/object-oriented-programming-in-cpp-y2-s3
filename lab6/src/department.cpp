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
    if (!teachers_.emplace(teacher.id, teacher).second) {
        throw std::invalid_argument("Преподаватель с таким идентификатором уже существует");
    }
}

void Department::updateTeacher(const Teacher& teacher) {
    auto it = teachers_.find(teacher.id);
    if (it == teachers_.end()) {
        throw std::out_of_range("Преподаватель не найден");
    }
    it->second = teacher;
}

void Department::removeTeacher(int id) {
    if (teachers_.erase(id) == 0) {
        throw std::out_of_range("Преподаватель не найден");
    }
}

void Department::addDiscipline(const Discipline& discipline) {
    if (!disciplines_.emplace(discipline.id, discipline).second) {
        throw std::invalid_argument("Дисциплина с таким идентификатором уже существует");
    }
}

void Department::updateDiscipline(const Discipline& discipline) {
    auto it = disciplines_.find(discipline.id);
    if (it == disciplines_.end()) {
        throw std::out_of_range("Дисциплина не найдена");
    }
    it->second = discipline;
}

void Department::removeDiscipline(int id) {
    if (disciplines_.erase(id) == 0) {
        throw std::out_of_range("Дисциплина не найдена");
    }
}

void Department::addWorkload(std::unique_ptr<Workload> workload) {
    if (workload == nullptr) {
        throw std::invalid_argument("Нагрузка не указана");
    }

    auto it = std::find_if(workloads_.begin(), workloads_.end(),
        [&workload](const auto& current) {
            return current->getId() == workload->getId();
        });

    if (it != workloads_.end()) {
        throw std::invalid_argument("Нагрузка с таким идентификатором уже существует");
    }

    workloads_.push_back(std::move(workload));
}

void Department::updateWorkload(std::unique_ptr<Workload> workload) {
    if (workload == nullptr) {
        throw std::invalid_argument("Нагрузка не указана");
    }

    auto it = std::find_if(workloads_.begin(), workloads_.end(),
        [&workload](const auto& current) {
            return current->getId() == workload->getId();
        });

    if (it == workloads_.end()) {
        throw std::out_of_range("Нагрузка не найдена");
    }

    *it = std::move(workload);
}

void Department::removeWorkload(int id) {
    auto count = std::erase_if(workloads_,
        [id](const auto& workload) {
            return workload->getId() == id;
        });

    if (count == 0) {
        throw std::out_of_range("Нагрузка не найдена");
    }
}

std::size_t Department::removeWorkloadsIf(
    const std::function<bool(const Workload&)>& condition) {
    return std::erase_if(workloads_,
        [&condition](const auto& workload) {
            return condition(*workload);
        });
}
