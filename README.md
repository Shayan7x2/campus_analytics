# Campus Analytics Engine

A multi-file, menu-driven data analytics system for a fictional university campus built in **C++ (C++11)**.  
No STL algorithms, no OOP (`class`), no `<ctime>` — only fundamental C++ constructs as required.

---

## Features

| Module | Capability |
|--------|-----------|
| **Student Ops** | Add / search / update / soft-delete students; BSAI-YY-XXX roll validation |
| **Course Ops** | Enroll / drop with prerequisite check, credit-load guard (max 21 hrs) |
| **Attendance** | Mark P/A/L, compute percentage, shortage list, undo last session |
| **Grades** | Quiz best-3-of-5, weighted total, letter grade, semester GPA, class stats |
| **Fee Tracker** | Record payments, late-fine (2%/week, manual date arithmetic), receipts |
| **Reports** | Merit list, attendance defaulters, fee defaulters, semester result, dept summary, export to file |
| **Bonus** | Search-as-you-type prefix filter loop (Student menu → option 7) |

---

## File Structure

```
campus_analytics/
├── main.cpp              ← Entry point, 3-level nested menu
├── filehandler.h/.cpp    ← All TXT read/write (M1)
├── student_ops.h/.cpp    ← Student CRUD (M2)
├── course_ops.h/.cpp     ← Enroll / drop (M3)
├── attendance.h/.cpp     ← Attendance marking & stats (M4)
├── grades.h/.cpp         ← Marks, GPA, statistics (M5)
├── fee_tracker.h/.cpp    ← Payments, fines, receipts (M6)
├── reports.h/.cpp        ← All formatted reports (M7)
├── Makefile
└── data/
    ├── students.txt
    ├── courses.txt
    ├── enrollments.txt
    ├── attendance_log.txt
    └── fees.txt
```

---

## Compilation

### Using Make
```bash
make
```

### Manual (g++)
```bash
g++ -std=c++11 -o campus_analytics \
    main.cpp filehandler.cpp student_ops.cpp course_ops.cpp \
    attendance.cpp grades.cpp fee_tracker.cpp reports.cpp
```

Tested with `g++ (GCC) 11+` on Linux. No external libraries required beyond standard C++11.

---

## Running

```bash
./campus_analytics
```

The program looks for the `data/` folder **relative to the current working directory**.  
Always run from the project root where `data/` sits.

---

## Sample Run

```
  ╔══════════════════════════════════════════════════╗
  ║       CAMPUS ANALYTICS ENGINE  v1.0             ║
  ║       BS Artificial Intelligence                ║
  ╚══════════════════════════════════════════════════╝

============ MAIN MENU ============
1. Student Management
2. Course Management
3. Attendance Management
4. Grades Management
5. Fee Management
6. Reports
0. Exit
===================================
Choice: 6

======= REPORTS =======
1. Merit List
...
Choice: 1

============================================================
                    MERIT LIST
============================================================
Rank  Roll          Name                    CGPA
------------------------------------------------------------
1     BSAI-23-006   Sana Pervez             3.90
2     BSAI-23-012   Maham Javed             3.80
3     BSAI-23-001   Ahmed Raza              3.75
...
```

---

## Data File Formats

| File | Header |
|------|--------|
| `students.txt` | `roll_no,name,department,semester,cgpa,status` |
| `courses.txt` | `course_code,course_name,credit_hours,instructor,capacity,enrolled,prerequisite` |
| `enrollments.txt` | `enrollment_id,roll_no,course_code,semester,enrollment_date,status` |
| `attendance_log.txt` | `log_id,roll_no,course_code,session_date,status` |
| `fees.txt` | `fee_id,roll_no,semester,total_fee,amount_paid,due_date,payment_date,payment_method,status` |

Fields containing commas are quoted automatically (e.g. `"Khan, Ahmed"`).  
Dates are stored as `DD-MM-YYYY`.

---

## PF Concepts Used

- Arrays, structs, functions, pointers-to-arrays
- File I/O (`ifstream`, `ofstream`, `ios::app`)
- Nested loops for sorting (selection sort, bubble sort)
- Manual string parsing (no `<regex>`, no `<ctime>`)
- Multi-file compilation with header guards
- `iomanip` (`setw`, `setfill`, `fixed`, `setprecision`)
- Enum for enroll result codes
- Lambda (C++11) for grade-point mapping

---

## Forbidden Headers — None Used

`<algorithm>` ✖ | `<map>` ✖ | `<set>` ✖ | `<ctime>` ✖ | `class` keyword ✖

---

## Commit History Guide

| Commit | Description |
|--------|-------------|
| `init: project skeleton and Makefile` | Initial structure |
| `feat(M1): filehandler - read/write/append/find` | File handler module |
| `feat(M2): student_ops - CRUD, validation, sort` | Student module |
| `feat(M3): course_ops - enroll/drop/prereq/credit` | Course module |
| `feat(M4): attendance - mark/undo/shortage/sheet` | Attendance module |
| `feat(M5): grades - marks/GPA/stats/penalty` | Grades module |
| `feat(M6): fee_tracker - payment/fine/receipt` | Fee module |
| `feat(M7): reports - merit/defaulters/semester` | Reports module |
| `feat(bonus): search-as-you-type prefix filter` | Bonus feature |
| `integrate: all modules wired into main menu` | Final integration |
