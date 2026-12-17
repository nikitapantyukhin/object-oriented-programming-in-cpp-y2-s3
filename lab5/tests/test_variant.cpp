#include <gtest/gtest.h>
#include <stdexcept>
#include <utility>
#include <sstream>

#include "student_tree.h"

void fillTree(StudentTree& tree) {
    tree.insert(Student("Ефимов", "807", 80));
    tree.insert(Student("Гусев", "807", 75));
    tree.insert(Student("Борисов", "807", 90));
    tree.insert(Student("Волков", "806", 70));
    tree.insert(Student("Антонов", "806", 85));
    tree.insert(Student("Дёмин", "806", 95));
}

void expectGrades(const Selection& selection,
                  const int grades[], std::size_t count) {
    ASSERT_EQ(selection.size(), count);

    for (std::size_t i = 0; i < count; ++i) {
        auto student = selection[i].lock();
        ASSERT_TRUE(student);
        EXPECT_EQ(student->getGrade(), grades[i]);
    }
}

TEST(StudentTest, FieldsAndComparison) {
    Student a("Иванов", "806", 75);
    Student b("Петров", "807", 75);
    Student c("Сидоров", "808", 90);

    EXPECT_EQ(a.getName(), "Иванов");
    EXPECT_EQ(a.getGroup(), "806");
    EXPECT_EQ(a.getGrade(), 75);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a < b);
    EXPECT_FALSE(b < a);
    EXPECT_TRUE(a < c);
    EXPECT_FALSE(a == c);

    EXPECT_THROW(Student("", "", -1), std::invalid_argument);
    EXPECT_THROW(Student("", "", 101), std::invalid_argument);
}

TEST(StudentTest, AliveCount) {
    EXPECT_EQ(Student::getAliveCount(), 0);

    {
        Student a("Иванов", "806", 75);
        Student b(a);
        Student c(std::move(b));

        EXPECT_EQ(Student::getAliveCount(), 3);

        a = c;
        c = std::move(a);

        EXPECT_EQ(Student::getAliveCount(), 3);
    }

    EXPECT_EQ(Student::getAliveCount(), 0);
}

TEST(TreeTest, EmptyTreeAndHeight) {
    StudentTree tree;

    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(tree.height(), 0u);
    EXPECT_TRUE(tree.select(AllSelector()).empty());
    EXPECT_TRUE(tree.find(Student("", "", 75)).expired());

    tree.insert(Student("", "", 80));
    EXPECT_EQ(tree.height(), 1u);

    tree.insert(Student("", "", 75));
    tree.insert(Student("", "", 70));
    EXPECT_EQ(tree.height(), 3u);
}

TEST(TreeTest, InsertAndDuplicate) {
    StudentTree tree;

    EXPECT_TRUE(tree.insert(Student("Иванов", "806", 75)));
    EXPECT_EQ(tree.size(), 1u);

    EXPECT_FALSE(tree.insert(Student("Петров", "807", 75)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(Student::getAliveCount(), 1);
}

TEST(TreeTest, FindStudent) {
    StudentTree tree;
    fillTree(tree);

    {
        auto student = tree.find(Student("", "", 75)).lock();

        ASSERT_TRUE(student);
        EXPECT_EQ(student->getName(), "Гусев");
        EXPECT_EQ(student->getGroup(), "807");
    }

    EXPECT_TRUE(tree.find(Student("", "", 77)).expired());

    EXPECT_TRUE(tree.remove(Student("", "", 75)));
    EXPECT_TRUE(tree.find(Student("", "", 75)).expired());
}

TEST(TreeTest, Traversals) {
    StudentTree tree;
    fillTree(tree);

    const int ascending[] = {70, 75, 80, 85, 90, 95};
    const int descending[] = {95, 90, 85, 80, 75, 70};

    expectGrades(tree.select(AllSelector()), ascending, 6);
    expectGrades(tree.reverseInOrder(), descending, 6);
}

TEST(TreeTest, RemoveLeaf) {
    StudentTree tree;
    fillTree(tree);

    EXPECT_TRUE(tree.remove(Student("", "", 70)));
    EXPECT_EQ(tree.size(), 5u);

    const int grades[] = {75, 80, 85, 90, 95};
    expectGrades(tree.select(AllSelector()), grades, 5);
}

TEST(TreeTest, RemoveWithOneChild) {
    StudentTree tree;
    fillTree(tree);

    EXPECT_TRUE(tree.remove(Student("", "", 75)));
    EXPECT_EQ(tree.size(), 5u);

    const int grades[] = {70, 80, 85, 90, 95};
    expectGrades(tree.select(AllSelector()), grades, 5);

    StudentTree second;
    second.insert(Student("", "", 50));
    second.insert(Student("", "", 70));
    second.insert(Student("", "", 80));

    EXPECT_TRUE(second.remove(Student("", "", 70)));
    EXPECT_EQ(second.size(), 2u);

    const int remaining[] = {50, 80};
    expectGrades(second.select(AllSelector()), remaining, 2);
}

TEST(TreeTest, RemoveWithTwoChildren) {
    StudentTree tree;
    fillTree(tree);
    tree.insert(Student("", "", 87));

    auto removed = tree.find(Student("", "", 80));
    auto successor = tree.find(Student("", "", 85));

    EXPECT_TRUE(tree.remove(Student("", "", 80)));
    EXPECT_EQ(tree.size(), 6u);

    EXPECT_TRUE(removed.expired());
    EXPECT_FALSE(successor.expired());

    EXPECT_EQ(successor.lock().get(),
              tree.find(Student("", "", 85)).lock().get());

    const int grades[] = {70, 75, 85, 87, 90, 95};
    expectGrades(tree.select(AllSelector()), grades, 6);
}

TEST(TreeTest, RemoveMissingAndLastNode) {
    StudentTree tree;
    tree.insert(Student("", "", 75));

    EXPECT_FALSE(tree.remove(Student("", "", 80)));
    EXPECT_EQ(tree.size(), 1u);

    EXPECT_TRUE(tree.remove(Student("", "", 75)));
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(tree.height(), 0u);

    EXPECT_FALSE(tree.remove(Student("", "", 75)));
}

TEST(TreeTest, Moving) {
    StudentTree first;
    fillTree(first);

    StudentTree second(std::move(first));

    EXPECT_EQ(first.size(), 0u);
    EXPECT_EQ(first.height(), 0u);
    EXPECT_EQ(second.size(), 6u);

    StudentTree third;
    third.insert(Student("", "", 50));

    auto old = third.find(Student("", "", 50));

    third = std::move(second);

    EXPECT_EQ(second.size(), 0u);
    EXPECT_EQ(second.height(), 0u);
    EXPECT_EQ(third.size(), 6u);
    EXPECT_TRUE(old.expired());

    const int grades[] = {70, 75, 80, 85, 90, 95};
    expectGrades(third.select(AllSelector()), grades, 6);
}

TEST(SelectorTest, GradeRange) {
    StudentTree tree;
    fillTree(tree);

    const int grades[] = {70, 75, 80, 85};
    expectGrades(tree.select(GradeSelector(70, 90)), grades, 4);

    EXPECT_TRUE(tree.select(GradeSelector(0, 60)).empty());
    EXPECT_TRUE(tree.select(GradeSelector(80, 80)).empty());

    EXPECT_THROW(GradeSelector(90, 70), std::invalid_argument);
}

TEST(SelectorTest, DifferentSelectors) {
    StudentTree tree;
    fillTree(tree);

    std::size_t size = tree.size();
    std::size_t height = tree.height();

    const int grades[] = {70, 75, 80, 85, 90, 95};
    expectGrades(tree.select(AllSelector()), grades, 6);

    EXPECT_EQ(tree.select(GradeSelector(70, 90)).size(), 4u);

    EXPECT_EQ(tree.size(), size);
    EXPECT_EQ(tree.height(), height);

    expectGrades(tree.select(AllSelector()), grades, 6);
}

TEST(SelectionTest, CapacityAndIndex) {
    Selection selection;

    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.capacity(), 0u);
    EXPECT_THROW(selection[0], std::out_of_range);

    auto student = std::make_shared<Student>("Иванов", "806", 75);

    selection.append(student);
    EXPECT_EQ(selection.capacity(), 1u);

    selection.append(student);
    EXPECT_EQ(selection.capacity(), 2u);

    selection.append(student);
    EXPECT_EQ(selection.capacity(), 4u);

    EXPECT_EQ(selection.size(), 3u);
    EXPECT_EQ(student.use_count(), 1);

    EXPECT_THROW(selection[3], std::out_of_range);
}

TEST(SelectionTest, Copying) {
    StudentTree tree;
    fillTree(tree);

    Selection first = tree.select(GradeSelector(70, 90));

    Selection second(first);
    Selection third;

    third = first;

    EXPECT_NE(&first[0], &second[0]);
    EXPECT_NE(&first[0], &third[0]);

    EXPECT_EQ(Student::getAliveCount(), 6);

    second.append(tree.find(Student("", "", 95)));

    EXPECT_EQ(first.size(), 4u);
    EXPECT_EQ(second.size(), 5u);
    EXPECT_EQ(third.size(), 4u);

    tree.remove(Student("", "", 75));

    EXPECT_TRUE(first[1].expired());
    EXPECT_TRUE(second[1].expired());
    EXPECT_TRUE(third[1].expired());
}

TEST(SelectionTest, Moving) {
    StudentTree tree;
    fillTree(tree);

    Selection first = tree.select(GradeSelector(70, 90));
    Selection second(std::move(first));

    EXPECT_TRUE(first.empty());
    EXPECT_EQ(first.capacity(), 0u);

    const int grades[] = {70, 75, 80, 85};
    expectGrades(second, grades, 4);

    Selection third = tree.select(AllSelector());
    third = std::move(second);

    EXPECT_TRUE(second.empty());
    EXPECT_EQ(second.capacity(), 0u);

    expectGrades(third, grades, 4);
}

TEST(SelectionTest, ExpiredReference) {
    StudentTree tree;
    fillTree(tree);

    Selection selection = tree.select(GradeSelector(70, 90));

    EXPECT_TRUE(tree.remove(Student("", "", 75)));

    EXPECT_EQ(selection.size(), 4u);
    EXPECT_TRUE(selection[1].expired());
    EXPECT_FALSE(selection[1].lock());

    EXPECT_FALSE(selection[0].expired());
    EXPECT_FALSE(selection[2].expired());
    EXPECT_FALSE(selection[3].expired());

    std::ostringstream out;
    out << selection;

    EXPECT_EQ(out.str(),
              "4\n"
              "Волков 806 70\n"
              "Ссылка истекла\n"
              "Ефимов 807 80\n"
              "Антонов 806 85\n");
}

TEST(SelectionTest, DestroySelection) {
    StudentTree tree;
    fillTree(tree);

    {
        Selection selection = tree.select(AllSelector());
        EXPECT_EQ(selection.size(), 6u);
    }

    EXPECT_EQ(tree.size(), 6u);
    EXPECT_EQ(Student::getAliveCount(), 6);
}

TEST(TreeTest, DestroyTree) {
    EXPECT_EQ(Student::getAliveCount(), 0);

    Selection selection;

    {
        StudentTree tree;
        fillTree(tree);

        EXPECT_EQ(Student::getAliveCount(), 6);

        selection = tree.select(AllSelector());

        EXPECT_TRUE(tree.remove(Student("", "", 80)));
        EXPECT_EQ(Student::getAliveCount(), 5);
    }

    EXPECT_EQ(Student::getAliveCount(), 0);
    EXPECT_EQ(selection.size(), 6u);

    for (std::size_t i = 0; i < selection.size(); ++i) {
        EXPECT_TRUE(selection[i].expired());
    }
}