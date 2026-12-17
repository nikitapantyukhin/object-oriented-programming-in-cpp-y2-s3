#pragma once

#include "workload.h"

class Criterion {
public:
    virtual bool matches(const Workload& workload) const = 0;
    virtual ~Criterion() = default;
};

class HoursCriterion : public Criterion {
private:
    int minHours_;

public:
    explicit HoursCriterion(int minHours);
    bool matches(const Workload& workload) const override;
};

class DisciplineCriterion : public Criterion {
private:
    int disciplineId_;

public:
    explicit DisciplineCriterion(int disciplineId);
    bool matches(const Workload& workload) const override;
};
