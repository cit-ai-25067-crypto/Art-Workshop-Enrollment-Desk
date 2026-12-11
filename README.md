# Art Workshop Enrollment Desk - Project 24

**Group 02:** Warood Badr, Tarteel Muqaddam, Safana Mohammed, Shahad Abdulrahman

A C++ console program that manages enrollment for drawing and clay workshops at an art center. Drawing uses paper sheets and clay work uses clay units. A booking is accepted only if all the required places and materials are available.

## Files

| File | Content |
|---|---|
| `main.cpp` | All seven classes and `main()` with the tests (single file) |
| `UML.png` | UML class diagram |
| `Test_Table.png` | Test table with results |

## Classes

- **GroupSize** (value object): number of requested places, from 1 to 5.
- **Learner** (external actor): ID and name of the person booking.
- **MaterialStore** (owned part): paper sheets and clay units, stored by value in the desk.
- **ArtWorkshop** (base class): ID, title, and remaining places.
- **DrawingWorkshop** and **ClayWorkshop** (derived classes): each one adds its own detail.
- **EnrollmentDesk** (coordinator): checks seats and materials together, and keeps the shared counter `groupEnrollments`.

## Build

```
g++ -std=c++11 -Wall -Wextra main.cpp -o project24
```

## Run

```
./project24
```

The program runs the tests automatically, then shows a menu:

1. Show records
2. Perform operation (workshop ID and number of people from 1 to 5)
3. Show totals (paper, clay, and the group enrollment counter)
4. Exit

## Notes

- The learner name is fixed in `main()` as `Test Learner`.
- The following values are not from the assignment. They were added so the program can run: theme `General`, object to make `Bowl`, clay workshop with 6 places, and 9 clay units.
