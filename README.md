# 🎓 University Advisor System

A robust, interactive C++ console-based application designed to help university students manage their academic pathways, track degree progress, plan course registrations, and receive dynamic academic advisement based on their GPAs and course prerequisites.

---

## ✨ Features

- **👤 Student Profile Management**
  - Setup and update student profile (Name, GPA, Current Semester).
  - Dynamically calculates completed and remaining semesters.
  - Track GPAs across individual completed semesters.

- **📚 Course Catalog & Prerequisite Validation**
  - A pre-defined database of **20 essential Computer Science courses** (from Semester 1 to Semester 8).
  - Dynamic check for up to **4 prerequisites per course** (e.g., *Senior Design Project I* requires *Object Oriented Programming*, *Database Systems*, *Software Engineering*, and *Communication Skills*).

- **🧠 Intelligent Registration & Credit Limits**
  - Recommends and restricts registration limits dynamically based on student standing (GPA):
    - **GPA ≥ 3.5 (Excellent Standing):** Max 21 credits (Suggested 18).
    - **GPA ≥ 2.5 (Good Standing):** Max 18 credits (Suggested 15).
    - **GPA < 2.5 (Probation/Warning):** Max 15 credits (Suggested 12).
  - Bulk registration support (register multiple courses simultaneously by entering space-separated codes).
  - Validation to prevent exceeding credit limits or registering without fulfilling prerequisites.

- **📈 Degree Progress Tracking**
  - View overall completed credits vs. remaining credits.
  - Interactive GPA breakdown for each completed semester.
  - View backlog courses (previous incomplete courses) that are available for registration.

- **📋 Comprehensive Advisory Report**
  - Get customized feedback on academic standing (Excellent, Good, or Warning).
  - Recommended next steps to improve or maintain your CGPA.

---

## 🛠️ How to Compile & Run

This project is written in standard C++ and has no external dependencies. It can be compiled using any modern C++ compiler (like `g++` or MSVC).

### Using standard GCC/G++:
```bash
# Compile the program
g++ -o UniversityAdvisor University_advisor.cpp

# Run the program
./UniversityAdvisor
```

### On Windows (using PowerShell / Command Prompt with GCC):
```powershell
g++ -o UniversityAdvisor.exe University_advisor.cpp
.\UniversityAdvisor.exe
```

---

## 💻 Project Structure

```
PF proj/
│
├── University_advisor.cpp  # Main source code file
├── .gitignore               # Configured Git ignore patterns for C++ build files
└── README.md                # Comprehensive project documentation
```

---

## 📖 Main Menu Options

1. **Update Student Profile:** Reset or adjust your current semester, name, and grades.
2. **View All Courses:** List the full course catalogue with course codes, credits, and semesters.
3. **View Eligible Courses:** Automatically filters and shows which courses in your current semester you are eligible to register for.
4. **Register Course:** Bulk-register for eligible courses or backlog courses.
5. **Drop Course:** Easily drop a registered course to free up credit hours.
6. **View Registered Courses:** Check the list of courses you have registered for the current semester along with total registered credit hours.
7. **View Degree Progress:** Visualize completed credits, CGPA per semester, and graduation readiness.
8. **Full Advisory Report:** View a printable comprehensive summary of your profile, standing, and academic tips.

---

## 📝 License
This project is open-source and available for educational purposes. Feel free to fork and enhance!
