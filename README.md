# Art Workshop Enrollment Desk - Project 24

**Group 02:** Warood Badr, Tarteel Muqaddam, Safana Mohammed, Shahad Abdulrahman

A C++ console program that manages enrollment for drawing and clay workshops at an art center. Drawing uses paper sheets and clay work uses clay units. A booking is accepted only if all the required places and materials are available.

## Files

| File | Content |
|---|---|
| `GroupSize.h` / `GroupSize.cpp` | Value object (from 1 to 5) |
| `Learner.h` / `Learner.cpp` | External actor (ID and name) |
| `MaterialStore.h` / `MaterialStore.cpp` | Paper and clay store (owned by value) |
| `ArtWorkshop.h` / `ArtWorkshop.cpp` | Base class, plus `DrawingWorkshop` and `ClayWorkshop` |
| `EnrollmentDesk.h` / `EnrollmentDesk.cpp` | Coordinator (enrollment desk) |
| `main.cpp` | Tests and menu |
| `UML.png` | UML class diagram |
| `Test_Table.png` | Test table with results |

## Build

```
g++ -std=c++11 -Wall -Wextra GroupSize.cpp Learner.cpp MaterialStore.cpp ArtWorkshop.cpp EnrollmentDesk.cpp main.cpp -o project24
```

## Run

```
./project24
```

The program runs the tests automatically, then shows a menu with four options:

1. Show records
2. Perform operation (asks for the workshop ID and the number of people from 1 to 5)
3. Show totals (paper, clay, and the group enrollment counter)
4. Exit

## Notes

- The learner name is fixed in `main.cpp` as `Test Learner`.
- The following values are not from the assignment. They were added so the program can run: theme `General`, object to make `Bowl`, clay workshop with 6 places, and 9 clay units.
