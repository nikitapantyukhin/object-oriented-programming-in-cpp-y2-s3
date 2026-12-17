#pragma once

#include "student.h"

class Selector {
public:
    virtual bool matches(const Student& student) const = 0;
    virtual ~Selector() = default;
};

class GradeSelector : public Selector {
private:
    int lo_;
    int hi_;

public:
    GradeSelector(int lo, int hi);
    bool matches(const Student& student) const override;
};

class AllSelector : public Selector {
public:
    bool matches(const Student& student) const override;
};
