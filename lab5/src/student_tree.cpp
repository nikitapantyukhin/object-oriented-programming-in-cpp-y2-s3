#include "student_tree.h"

#include <algorithm>
#include <utility>

struct StudentTree::Node {
    std::shared_ptr<Student> data;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    Node(const Student& student)
        : data(std::make_shared<Student>(student)) {}
};

StudentTree::StudentTree()
    : root_(nullptr), size_(0) {}

StudentTree::StudentTree(StudentTree&& other)
    : root_(std::move(other.root_)), size_(other.size_) {
    other.size_ = 0;
}

StudentTree& StudentTree::operator=(StudentTree&& other) {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = other.size_;

        other.size_ = 0;
    }

    return *this;
}

StudentTree::~StudentTree() = default;

bool StudentTree::insert(const Student& student) {
    if (insertNode(root_, student)) {
        ++size_;
        return true;
    }

    return false;
}

bool StudentTree::insertNode(std::unique_ptr<Node>& node, const Student& student) {
    if (!node) {
        node = std::make_unique<Node>(student);
        return true;
    }

    if (student < *node->data) {
        return insertNode(node->left, student);
    }

    if (*node->data < student) {
        return insertNode(node->right, student);
    }

    return false;
}

std::weak_ptr<const Student> StudentTree::find(const Student& student) const {
    return findNode(root_, student);
}

std::weak_ptr<const Student> StudentTree::findNode(
    const std::unique_ptr<Node>& node, const Student& student) const {
    if (!node) {
        return {};
    }

    if (student == *node->data) {
        return node->data;
    }

    if (student < *node->data) {
        return findNode(node->left, student);
    }

    return findNode(node->right, student);
}

bool StudentTree::remove(const Student& student) {
    if (removeNode(root_, student)) {
        --size_;
        return true;
    }

    return false;
}

bool StudentTree::removeNode(std::unique_ptr<Node>& node, const Student& student) {
    if (!node) {
        return false;
    }

    if (student < *node->data) {
        return removeNode(node->left, student);
    }

    if (*node->data < student) {
        return removeNode(node->right, student);
    }

    if (!node->left) {
        auto old = std::move(node);
        node = std::move(old->right);
    } else if (!node->right) {
        auto old = std::move(node);
        node = std::move(old->left);
    } else {
        node->data = extractMin(node->right);
    }

    return true;
}

std::shared_ptr<Student> StudentTree::extractMin(std::unique_ptr<Node>& node) {
    if (node->left) {
        return extractMin(node->left);
    }

    auto old = std::move(node);
    node = std::move(old->right);

    return std::move(old->data);
}

std::size_t StudentTree::size() const {
    return size_;
}

std::size_t StudentTree::height() const {
    return heightNode(root_);
}

std::size_t StudentTree::heightNode(const std::unique_ptr<Node>& node) const {
    if (!node) {
        return 0;
    }

    return 1 + std::max(heightNode(node->left), heightNode(node->right));
}

Selection StudentTree::select(const Selector& selector) const {
    Selection result;
    selectNode(root_, selector, result);
    return result;
}

void StudentTree::selectNode(const std::unique_ptr<Node>& node,
                             const Selector& selector, Selection& result) const {
    if (!node) {
        return;
    }

    selectNode(node->left, selector, result);

    if (selector.matches(*node->data)) {
        result.append(node->data);
    }

    selectNode(node->right, selector, result);
}

Selection StudentTree::reverseInOrder() const {
    Selection result;
    reverseNode(root_, result);
    return result;
}

void StudentTree::reverseNode(const std::unique_ptr<Node>& node,
                              Selection& result) const {
    if (!node) {
        return;
    }

    reverseNode(node->right, result);
    result.append(node->data);
    reverseNode(node->left, result);
}
