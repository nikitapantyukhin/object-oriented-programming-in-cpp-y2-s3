#pragma once

#include "workload.h"
#include "criterion.h"

#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>

struct Teacher {
    int id;
    std::string name;
};

struct Discipline {
    int id;
    std::string name;
};

class Department {
private:
    std::map<int, Teacher> teachers_;
    std::map<int, Discipline> disciplines_;
    std::vector<std::unique_ptr<Workload>> workloads_;

    void checkWorkload(const Workload* workload) const;

public:
    const std::map<int, Teacher>& teachers() const;
    const std::map<int, Discipline>& disciplines() const;
    std::vector<const Workload*> workloads() const;

    void addTeacher(const Teacher& teacher);
    void updateTeacher(const Teacher& teacher);
    void removeTeacher(int id);

    void addDiscipline(const Discipline& discipline);
    void updateDiscipline(const Discipline& discipline);
    void removeDiscipline(int id);

    void addWorkload(std::unique_ptr<Workload> workload);
    void updateWorkload(std::unique_ptr<Workload> workload);
    void removeWorkload(int id);

    std::size_t removeByCriterion(const Criterion& criterion);
};
