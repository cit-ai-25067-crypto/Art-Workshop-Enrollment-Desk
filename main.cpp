#include <iostream>
#include <string>
#include "Project24.h"

using namespace project01;

void printWorkshop(const ArtWorkshop& workshop) {
    workshop.show();
}

int main() {
    Learner booker(1, "Test Learner");

    // Inner scope: trace construction and destruction
    {
        std::cout << "--- inner scope start ---\n";
        MaterialStore tempStore(1, 1);
        EnrollmentDesk tempDesk(booker, tempStore);
        std::cout << "--- inner scope end ---\n";
    }

    // Objects outlive the desk
    DrawingWorkshop drawing(1, "Drawing Workshop", 4, "General");
    ClayWorkshop clay(2, "Clay Workshop", 6, "Bowl");
    MaterialStore store(10, 9);
    EnrollmentDesk desk(booker, store);
    desk.addWorkshop(&drawing);
    desk.addWorkshop(&clay);

    // Copy: changing the copy does not change the original
    GroupSize original(3);
    GroupSize copy = original;
    copy.setValue(5);
    std::cout << "original: " << original << " | copy: " << copy << "\n";

    std::cout << "GroupSize(2) == GroupSize(2): "
              << (GroupSize(2) == GroupSize(2) ? "true" : "false") << "\n";

    // Numerical example
    std::cout << "\n== Numerical example ==\n";
    std::cout << "Enroll 3 learners in drawing: "
              << (desk.enroll(1, 3) ? "accepted" : "rejected") << "\n";
    desk.showTotals();
    printWorkshop(drawing);

    // Extra check 1
    std::cout << "\n== Extra check 1: 2 more learners in drawing ==\n";
    std::cout << (desk.enroll(1, 2) ? "accepted" : "rejected") << "\n";

    // Extra check 2
    std::cout << "\n== Extra check 2: one clay learner ==\n";
    desk.showTotals();
    std::cout << (desk.enroll(2) ? "accepted" : "rejected") << "\n";
    desk.showTotals();

    // Duplicate ID refusal
    std::cout << "\n== Duplicate ID refusal ==\n";
    std::cout << (desk.addWorkshop(&drawing) ? "added" : "refused") << "\n";

    // Runtime report
    std::cout << "\n== Runtime report ==\n";
    desk.showRecords();

    // Slicing
    ArtWorkshop sliced = drawing;
    std::cout << "Sliced copy (base only): ";
    sliced.show();

    // Menu
    int choice = 0;
    while (true) {
        std::cout << "\n1) Show records  2) Perform operation  3) Show totals  4) Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            break;
        }
        if (choice == 1) {
            desk.showRecords();
        } else if (choice == 2) {
            int id = 0;
            int people = 0;
            std::cout << "Workshop id: ";
            std::cin >> id;
            std::cout << "People (1-5): ";
            std::cin >> people;
            std::cout << (desk.enroll(id, people) ? "Success\n" : "Refused\n");
        } else if (choice == 3) {
            desk.showTotals();
        } else if (choice == 4) {
            break;
        }
    }
    return 0;
}
