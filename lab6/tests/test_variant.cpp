#include <gtest/gtest.h>

#include "services.h"

#include <stdexcept>

void fill(CommandService& commands) {
    commands.addTeacher(1, "Иванов");
    commands.addTeacher(2, "Петров");
    commands.addDiscipline(1, "ООП");
    commands.addDiscipline(2, "Математика");
    commands.addWorkload(std::make_unique<Lecture>(1, 1, 1, 36));
    commands.addWorkload(std::make_unique<Practice>(2, 1, 1, 18));
    commands.addWorkload(std::make_unique<Lecture>(3, 2, 2, 72));
}

TEST(WorkloadTest, Lecture) {
    Lecture lecture(1, 2, 3, 20);

    EXPECT_EQ(lecture.getId(), 1);
    EXPECT_EQ(lecture.getTeacherId(), 2);
    EXPECT_EQ(lecture.getDisciplineId(), 3);
    EXPECT_EQ(lecture.getHours(), 20);
    EXPECT_EQ(lecture.type(), "Лекция");
    EXPECT_DOUBLE_EQ(lecture.weightedHours(), 30.0);
}

TEST(WorkloadTest, Practice) {
    Practice practice(1, 2, 3, 20);

    EXPECT_EQ(practice.type(), "Практика");
    EXPECT_DOUBLE_EQ(practice.weightedHours(), 20.0);
}

TEST(WorkloadTest, InvalidHours) {
    EXPECT_THROW(Lecture(1, 1, 1, 0), std::invalid_argument);
    EXPECT_THROW(Practice(1, 1, 1, -5), std::invalid_argument);
}

TEST(TeacherTest, AddFindUpdateRemove) {
    Department department;
    CommandService commands(department);
    QueryService queries(department);

    commands.addTeacher(1, "Иванов");
    ASSERT_NE(queries.findTeacher(1), nullptr);
    EXPECT_EQ(queries.findTeacher(1)->name, "Иванов");

    commands.updateTeacher(1, "Петров");
    EXPECT_EQ(queries.findTeacher(1)->name, "Петров");

    commands.removeTeacher(1);
    EXPECT_EQ(queries.findTeacher(1), nullptr);
}

TEST(TeacherTest, DuplicateAndInvalid) {
    Department department;
    CommandService commands(department);

    commands.addTeacher(1, "Иванов");
    EXPECT_THROW(commands.addTeacher(1, "Петров"), std::invalid_argument);
    EXPECT_THROW(commands.addTeacher(0, "Иванов"), std::invalid_argument);
    EXPECT_THROW(commands.addTeacher(2, ""), std::invalid_argument);
}

TEST(TeacherTest, CannotRemoveReferencedTeacher) {
    Department department;
    CommandService commands(department);
    fill(commands);

    EXPECT_THROW(commands.removeTeacher(1), std::invalid_argument);
}

TEST(DisciplineTest, AddFindUpdateRemove) {
    Department department;
    CommandService commands(department);
    QueryService queries(department);

    commands.addDiscipline(1, "ООП");
    ASSERT_NE(queries.findDiscipline(1), nullptr);
    EXPECT_EQ(queries.findDiscipline(1)->name, "ООП");

    commands.updateDiscipline(1, "Математика");
    EXPECT_EQ(queries.findDiscipline(1)->name, "Математика");

    commands.removeDiscipline(1);
    EXPECT_EQ(queries.findDiscipline(1), nullptr);
}

TEST(DisciplineTest, DuplicateAndInvalid) {
    Department department;
    CommandService commands(department);

    commands.addDiscipline(1, "ООП");
    EXPECT_THROW(commands.addDiscipline(1, "Математика"), std::invalid_argument);
    EXPECT_THROW(commands.addDiscipline(-1, "Математика"), std::invalid_argument);
    EXPECT_THROW(commands.addDiscipline(2, ""), std::invalid_argument);
}

TEST(DisciplineTest, CannotRemoveReferencedDiscipline) {
    Department department;
    CommandService commands(department);
    fill(commands);

    EXPECT_THROW(commands.removeDiscipline(1), std::invalid_argument);
}

TEST(CommandTest, WorkloadCrud) {
    Department department;
    CommandService commands(department);
    QueryService queries(department);
    fill(commands);

    ASSERT_NE(queries.findWorkload(1), nullptr);
    EXPECT_EQ(queries.findWorkload(1)->getHours(), 36);

    commands.updateWorkload(std::make_unique<Practice>(1, 2, 2, 24));
    ASSERT_NE(queries.findWorkload(1), nullptr);
    EXPECT_EQ(queries.findWorkload(1)->getHours(), 24);
    EXPECT_EQ(queries.findWorkload(1)->getTeacherId(), 2);
    EXPECT_EQ(queries.findWorkload(1)->getDisciplineId(), 2);
    EXPECT_EQ(queries.findWorkload(1)->type(), "Практика");

    commands.removeWorkload(1);
    EXPECT_EQ(queries.findWorkload(1), nullptr);
    EXPECT_EQ(queries.allWorkloads().size(), 2u);
}

TEST(CommandTest, DuplicateWorkload) {
    Department department;
    CommandService commands(department);
    fill(commands);

    EXPECT_THROW(commands.addWorkload(std::make_unique<Lecture>(1, 1, 1, 10)),
                 std::invalid_argument);
}

TEST(CommandTest, InvalidReferencesAndNull) {
    Department department;
    CommandService commands(department);
    QueryService queries(department);
    fill(commands);

    EXPECT_THROW(commands.addWorkload(std::make_unique<Lecture>(4, 99, 1, 10)),
                 std::invalid_argument);
    EXPECT_THROW(commands.updateWorkload(std::make_unique<Lecture>(1, 1, 99, 10)),
                 std::invalid_argument);
    EXPECT_THROW(commands.addWorkload(nullptr), std::invalid_argument);
    EXPECT_EQ(queries.findWorkload(1)->getHours(), 36);
    EXPECT_EQ(queries.allWorkloads().size(), 3u);
}

TEST(CommandTest, MissingRecords) {
    Department department;
    CommandService commands(department);
    fill(commands);

    EXPECT_THROW(commands.updateTeacher(99, "Название"), std::out_of_range);
    EXPECT_THROW(commands.removeDiscipline(99), std::out_of_range);
    EXPECT_THROW(commands.removeWorkload(99), std::out_of_range);
    EXPECT_THROW(commands.updateWorkload(std::make_unique<Lecture>(99, 1, 1, 20)),
                 std::out_of_range);
}

TEST(CriterionTest, Hours) {
    Lecture lecture(1, 1, 1, 36);
    HoursCriterion minimum(36);
    HoursCriterion higher(37);

    EXPECT_TRUE(minimum.matches(lecture));
    EXPECT_FALSE(higher.matches(lecture));
}

TEST(CriterionTest, Discipline) {
    Practice practice(1, 1, 2, 18);
    DisciplineCriterion first(1);
    DisciplineCriterion second(2);

    EXPECT_FALSE(first.matches(practice));
    EXPECT_TRUE(second.matches(practice));
}

TEST(QueryTest, Search) {
    Department department;
    CommandService commands(department);
    QueryService queries(department);
    fill(commands);

    auto result = queries.search(HoursCriterion(30));

    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0]->getId(), 1);
    EXPECT_EQ(result[1]->getId(), 3);
    EXPECT_EQ(queries.search(DisciplineCriterion(1)).size(), 2u);
    EXPECT_TRUE(queries.search(HoursCriterion(100)).empty());
}

TEST(QueryTest, Count) {
    Department department;
    CommandService commands(department);
    QueryService queries(department);
    fill(commands);

    EXPECT_EQ(queries.count(HoursCriterion(30)), 2u);
    EXPECT_EQ(queries.count(DisciplineCriterion(2)), 1u);
    EXPECT_EQ(queries.count(DisciplineCriterion(99)), 0u);
}

TEST(QueryTest, SumAndAverage) {
    Department department;
    CommandService commands(department);
    QueryService queries(department);
    fill(commands);

    EXPECT_EQ(queries.sumHours(), 126);
    EXPECT_DOUBLE_EQ(queries.averageHours(), 42.0);
}

TEST(QueryTest, TopN) {
    Department department;
    CommandService commands(department);
    QueryService queries(department);
    fill(commands);

    auto result = queries.topN(2);

    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0]->getHours(), 72);
    EXPECT_EQ(result[1]->getHours(), 36);
    EXPECT_EQ(queries.allWorkloads()[0]->getId(), 1);
    EXPECT_EQ(queries.topN(10).size(), 3u);
    EXPECT_TRUE(queries.topN(0).empty());
    EXPECT_THROW(queries.topN(-1), std::invalid_argument);
}

TEST(QueryTest, EmptyDepartment) {
    Department department;
    QueryService queries(department);

    EXPECT_EQ(queries.sumHours(), 0);
    EXPECT_DOUBLE_EQ(queries.averageHours(), 0.0);
    EXPECT_TRUE(queries.topN(5).empty());
    EXPECT_TRUE(queries.search(HoursCriterion(0)).empty());
}

TEST(CommandTest, RemoveByCriterion) {
    Department department;
    CommandService commands(department);
    QueryService queries(department);
    fill(commands);

    EXPECT_EQ(commands.removeByCriterion(DisciplineCriterion(1)), 2u);
    EXPECT_EQ(queries.allWorkloads().size(), 1u);
    EXPECT_EQ(queries.findWorkload(1), nullptr);
    EXPECT_EQ(queries.findWorkload(2), nullptr);
    EXPECT_NE(queries.findWorkload(3), nullptr);
    EXPECT_EQ(commands.removeByCriterion(HoursCriterion(100)), 0u);

    commands.removeTeacher(1);
    commands.removeDiscipline(1);
    EXPECT_EQ(queries.findTeacher(1), nullptr);
    EXPECT_EQ(queries.findDiscipline(1), nullptr);
}
