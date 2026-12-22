#pragma once

#include <cstddef>
#include <memory>

#include "student.h"
#include "selector.h"
#include "selection.h"

class StudentTree {
private:
    struct Node {
        std::shared_ptr<Student> data;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;

        Node(const Student& student)
            : data(std::make_shared<Student>(student)) {}
    };

    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;

    bool insertNode(std::unique_ptr<Node>& node, const Student& student);
    bool removeNode(std::unique_ptr<Node>& node, const Student& student);
    std::shared_ptr<Student> extractMin(std::unique_ptr<Node>& node);

    std::weak_ptr<const Student> findNode(
        const std::unique_ptr<Node>& node, const Student& student) const;

    std::size_t heightNode(const std::unique_ptr<Node>& node) const;

    void selectNode(const std::unique_ptr<Node>& node,
                    const Selector& selector, Selection& result) const;

    void reverseNode(const std::unique_ptr<Node>& node, Selection& result) const;

public:
    StudentTree() = default;
    StudentTree(const StudentTree& other) = delete;
    StudentTree& operator=(const StudentTree& other) = delete;
    StudentTree(StudentTree&& other);
    StudentTree& operator=(StudentTree&& other);
    ~StudentTree() = default;

    bool insert(const Student& student);
    bool remove(const Student& student);
    std::weak_ptr<const Student> find(const Student& student) const;

    std::size_t size() const;
    std::size_t height() const;

    Selection select(const Selector& selector) const;
    Selection reverseInOrder() const;
};
