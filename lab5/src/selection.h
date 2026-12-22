#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>

#include "student.h"

class Selection {
private:
    std::unique_ptr<std::weak_ptr<const Student>[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

public:
    Selection() = default;
    Selection(const Selection& other);
    Selection(Selection&& other);
    Selection& operator=(const Selection& other);
    Selection& operator=(Selection&& other);
    ~Selection() = default;

    void append(std::weak_ptr<const Student> student);

    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;
    const std::weak_ptr<const Student>& operator[](std::size_t index) const;
};

std::ostream& operator<<(std::ostream& out, const Selection& selection);
