#include "criterion.h"

#include <stdexcept>

HoursCriterion::HoursCriterion(int minHours)
    : minHours_(minHours) {
        if (minHours < 0) {
            throw std::invalid_argument("Минимальное количество часов не может быть отрицательным");
        }
    }

bool HoursCriterion::matches(const Workload& workload) const {
    return workload.getHours() >= minHours_;
}

DisciplineCriterion::DisciplineCriterion(int disciplineId)
    : disciplineId_(disciplineId) {
        if (disciplineId <= 0) {
            throw std::invalid_argument("Идентификатор дисциплины должен быть положительным");
        }
    }

bool DisciplineCriterion::matches(const Workload& workload) const {
    return workload.getDisciplineId() == disciplineId_;
}
