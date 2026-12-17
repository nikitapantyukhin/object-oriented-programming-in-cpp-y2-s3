#pragma once

#include <string>

class Workload {
private:
    int id_;
    int teacherId_;
    int disciplineId_;
    int hours_;

public:
    Workload(int id, int teacherId, int disciplineId, int hours);
    virtual ~Workload() = default;

    int getId() const;
    int getTeacherId() const;
    int getDisciplineId() const;
    int getHours() const;

    virtual std::string type() const = 0;
    virtual double weightedHours() const = 0;
};

class Lecture : public Workload {
public:
    Lecture(int id, int teacherId, int disciplineId, int hours);

    std::string type() const override;
    double weightedHours() const override;
};

class Practice : public Workload {
public:
    Practice(int id, int teacherId, int disciplineId, int hours);

    std::string type() const override;
    double weightedHours() const override;
};
