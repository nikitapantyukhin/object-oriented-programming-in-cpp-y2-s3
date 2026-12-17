#pragma once

#include "criterion.h"
#include "department.h"

class CommandService {
private:
    Department& department_;

    void checkWorkload(const Workload* workload) const;

public:
    explicit CommandService(Department& department);

    void addTeacher(int id, const std::string& name);
    void updateTeacher(int id, const std::string& name);
    void removeTeacher(int id);

    void addDiscipline(int id, const std::string& name);
    void updateDiscipline(int id, const std::string& name);
    void removeDiscipline(int id);

    void addWorkload(std::unique_ptr<Workload> workload);
    void updateWorkload(std::unique_ptr<Workload> workload);
    void removeWorkload(int id);

    std::size_t removeByCriterion(const Criterion& criterion);
};

class QueryService {
private:
    const Department& department_;

public:
    explicit QueryService(const Department& department);

    const Teacher* findTeacher(int id) const;
    const Discipline* findDiscipline(int id) const;
    const Workload* findWorkload(int id) const;

    const std::map<int, Teacher>& allTeachers() const;
    const std::map<int, Discipline>& allDisciplines() const;
    std::vector<const Workload*> allWorkloads() const;

    std::vector<const Workload*> search(const Criterion& criterion) const;
    std::size_t count(const Criterion& criterion) const;
    long long sumHours() const;
    double averageHours() const;
    std::vector<const Workload*> topN(int n) const;
};
