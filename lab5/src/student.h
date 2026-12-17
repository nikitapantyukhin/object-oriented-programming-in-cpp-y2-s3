#pragma once

#include <iosfwd>
#include <string>

class Student {
private:
    std::string name_;
    std::string group_;
    int grade_;

    static int aliveCount_;

public:
    Student(const std::string& name, const std::string& group, int grade);
    Student(const Student& other);
    Student(Student&& other);
    Student& operator=(const Student& other) = default;
    Student& operator=(Student&& other) = default;
    ~Student();

    const std::string& getName() const;
    const std::string& getGroup() const;
    int getGrade() const;

    static int getAliveCount();

    bool operator<(const Student& other) const;
    bool operator==(const Student& other) const;
};

std::ostream& operator<<(std::ostream& out, const Student& student);
