#include "selection.h"

#include <ostream>
#include <stdexcept>
#include <utility>

Selection::Selection()
    : data_(nullptr), size_(0), capacity_(0) {}

Selection::Selection(const Selection& other)
    : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ != 0) {
        data_ = std::make_unique<std::weak_ptr<const Student>[]>(capacity_);

        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
}

Selection::Selection(Selection&& other)
    : data_(std::move(other.data_)),
      size_(other.size_),
      capacity_(other.capacity_) {
    other.size_ = 0;
    other.capacity_ = 0;
}

Selection& Selection::operator=(const Selection& other) {
    if (this != &other) {
        Selection temp(other);
        *this = std::move(temp);
    }

    return *this;
}

Selection& Selection::operator=(Selection&& other) {
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.size_ = 0;
        other.capacity_ = 0;
    }

    return *this;
}

void Selection::append(std::weak_ptr<const Student> student) {
    if (size_ == capacity_) {
        std::size_t newCapacity = 1;

        if (capacity_ != 0) {
            newCapacity = capacity_ * 2;
        }

        auto newData = std::make_unique<std::weak_ptr<const Student>[]>(newCapacity);

        for (std::size_t i = 0; i < size_; ++i) {
            newData[i] = data_[i];
        }

        data_ = std::move(newData);
        capacity_ = newCapacity;
    }

    data_[size_] = std::move(student);
    ++size_;
}

std::size_t Selection::size() const {
    return size_;
}

std::size_t Selection::capacity() const {
    return capacity_;
}

bool Selection::empty() const {
    return size_ == 0;
}

const std::weak_ptr<const Student>& Selection::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Индекс за границами выборки");
    }

    return data_[index];
}

std::ostream& operator<<(std::ostream& out, const Selection& selection) {
    out << selection.size() << '\n';

    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (auto student = selection[i].lock()) {
            out << *student << '\n';
        } else {
            out << "Ссылка истекла\n";
        }
    }

    return out;
}
