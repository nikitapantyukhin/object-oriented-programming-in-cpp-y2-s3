#include "selector.h"

#include <stdexcept>

GradeSelector::GradeSelector(int lo, int hi)
    : lo_(lo), hi_(hi) {
        if (lo > hi) {
            throw std::invalid_argument("Нижняя граница больше верхней");
        }
    }

bool GradeSelector::matches(const Student& student) const {
    return student.getGrade() >= lo_ && student.getGrade() < hi_;
}

bool AllSelector::matches(const Student&) const {
    return true;
}
