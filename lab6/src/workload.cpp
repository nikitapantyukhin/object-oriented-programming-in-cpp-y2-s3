#include "workload.h"

#include <stdexcept>

Workload::Workload(int id, int teacherId, int disciplineId, int hours)
    : id_(id), teacherId_(teacherId), disciplineId_(disciplineId), hours_(hours) {
        if (id <= 0 || teacherId <= 0 || disciplineId <= 0 || hours <= 0) {
            throw std::invalid_argument("Идентификаторы и количество часов должны быть положительными");
        }
    }

int Workload::getId() const {
    return id_;
}

int Workload::getTeacherId() const {
    return teacherId_;
}

int Workload::getDisciplineId() const {
    return disciplineId_;
}

int Workload::getHours() const {
    return hours_;
}

Lecture::Lecture(int id, int teacherId, int disciplineId, int hours)
    : Workload(id, teacherId, disciplineId, hours) {}

std::string Lecture::type() const {
    return "Лекция";
}

double Lecture::weightedHours() const {
    return getHours() * 1.5;
}

Practice::Practice(int id, int teacherId, int disciplineId, int hours)
    : Workload(id, teacherId, disciplineId, hours) {}

std::string Practice::type() const {
    return "Практика";
}

double Practice::weightedHours() const {
    return getHours();
}
