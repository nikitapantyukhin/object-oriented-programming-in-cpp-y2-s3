#include "student.h"

#include <ostream>
#include <stdexcept>
#include <utility>

int Student::aliveCount_ = 0;

Student::Student(const std::string& name, const std::string& group, int grade)
    : name_(name), group_(group), grade_(grade) {
    if (grade < 0 || grade > 100) {
        throw std::invalid_argument("Балл должен быть от 0 до 100");
    }

    ++aliveCount_;
}

Student::Student(const Student& other)
    : name_(other.name_), group_(other.group_), grade_(other.grade_) {
    ++aliveCount_;
}

Student::Student(Student&& other)
    : name_(std::move(other.name_)),
      group_(std::move(other.group_)),
      grade_(other.grade_) {
    ++aliveCount_;
}

Student::~Student() {
    --aliveCount_;
}

const std::string& Student::getName() const {
    return name_;
}

const std::string& Student::getGroup() const {
    return group_;
}

int Student::getGrade() const {
    return grade_;
}

int Student::getAliveCount() {
    return aliveCount_;
}

bool Student::operator<(const Student& other) const {
    return grade_ < other.grade_;
}

bool Student::operator==(const Student& other) const {
    return grade_ == other.grade_;
}

std::ostream& operator<<(std::ostream& out, const Student& student) {
    return out << student.getName() << ' '
               << student.getGroup() << ' '
               << student.getGrade();
}
