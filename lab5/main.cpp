#include <exception>
#include <iostream>
#include <limits>
#include <string>

#include "student_tree.h"

void demonstrateVariant() {
    StudentTree tree;
    tree.insert(Student("Ефимов", "807", 80));
    tree.insert(Student("Гусев", "807", 75));
    tree.insert(Student("Борисов", "807", 90));
    tree.insert(Student("Волков", "806", 70));
    tree.insert(Student("Антонов", "806", 85));
    tree.insert(Student("Дёмин", "806", 95));

    std::cout << "Симметричный обход:\n" << tree.select(AllSelector());

    Selection selection = tree.select(GradeSelector(70, 90));
    std::cout << "Выборка по баллам [70, 90):\n" << selection;

    tree.remove(Student("", "", 75));
    std::cout << "Та же выборка после удаления студента с баллом 75:\n"
              << selection;
}

void printMenu() {
    std::cout << "\nМеню\n"
              << "1. Добавить студента\n"
              << "2. Удалить студента\n"
              << "3. Найти студента\n"
              << "4. Вывести студентов по возрастанию баллов\n"
              << "5. Вывести студентов по убыванию баллов\n"
              << "6. Размер и высота дерева\n"
              << "7. Создать выборку по диапазону баллов\n"
              << "8. Вывести последнюю выборку\n"
              << "9. Демонстрация варианта\n"
              << "0. Выход\n"
              << "Введите команду: ";
}

int main() {
    StudentTree tree;
    Selection selection;
    AllSelector all;

    while (true) {
        printMenu();

        int command;

        if (!(std::cin >> command)) {
            if (std::cin.eof()) {
                break;
            }

            std::cout << "Ошибка ввода\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        try {
            switch (command) {
                case 1: {
                    std::string name;
                    std::string group;
                    int grade;

                    std::cout << "Введите фамилию, группу и балл: ";

                    if (std::cin >> name >> group >> grade) {
                        if (tree.insert(Student(name, group, grade))) {
                            std::cout << "Студент добавлен\n";
                        } else {
                            std::cout << "Студент с таким баллом уже существует\n";
                        }
                    }

                    break;
                }

                case 2: {
                    int grade;
                    std::cout << "Введите балл удаляемого студента: ";

                    if (std::cin >> grade) {
                        if (tree.remove(Student("", "", grade))) {
                            std::cout << "Студент удалён\n";
                        } else {
                            std::cout << "Студент не найден\n";
                        }
                    }

                    break;
                }

                case 3: {
                    int grade;
                    std::cout << "Введите балл студента: ";

                    if (std::cin >> grade) {
                        if (auto student = tree.find(Student("", "", grade)).lock()) {
                            std::cout << *student << '\n';
                        } else {
                            std::cout << "Студент не найден\n";
                        }
                    }

                    break;
                }

                case 4:
                    std::cout << tree.select(all);
                    break;

                case 5:
                    std::cout << tree.reverseInOrder();
                    break;

                case 6:
                    std::cout << "Размер дерева: " << tree.size() << '\n';
                    std::cout << "Высота дерева: " << tree.height() << '\n';
                    break;

                case 7: {
                    int lo;
                    int hi;
                    std::cout << "Введите нижнюю и верхнюю границы [lo, hi): ";

                    if (std::cin >> lo >> hi) {
                        GradeSelector selector(lo, hi);
                        selection = tree.select(selector);
                        std::cout << selection;
                    }

                    break;
                }

                case 8:
                    std::cout << selection;
                    break;

                case 9:
                    demonstrateVariant();
                    break;

                case 0:
                    return 0;

                default:
                    std::cout << "Неизвестная команда\n";
            }
        } catch (const std::exception& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }

        if (std::cin.eof()) {
            break;
        }

        if (!std::cin) {
            std::cout << "Ошибка ввода\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    return 0;
}
