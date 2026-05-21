#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;

#define MAX_COURSES 40
#define MAX_REGISTERED 10

// =========================
// COURSE DATA
// =========================

char courseCodes[MAX_COURSES][20];
char courseTitles[MAX_COURSES][100];

int courseSemester[MAX_COURSES];
int courseCredits[MAX_COURSES];

char prereq1[MAX_COURSES][20];
char prereq2[MAX_COURSES][20];
char prereq3[MAX_COURSES][20];
char prereq4[MAX_COURSES][20];
float semesterGPA[8]; // stores CGPA per semester

int totalCourses = 0;

// =========================
// STUDENT DATA
// =========================

char studentName[50];

float studentGPA;

int currentSemester;
int completedSemesters;

char completedCourses[MAX_COURSES][20];
int totalCompleted = 0;

char registeredCourses[MAX_REGISTERED][20];
int totalRegistered = 0;

int currentCredits = 0;

int suggestedCredits = 15;
int maximumCredits = 18;

// =========================
// FUNCTION PROTOTYPES
// =========================

void initializeCourses();

void inputStudentProfile();

void displayMenu();

void displayAllCourses();

void showEligibleCourses();

void showAvailableCoursesForRegistration();

void registerCourse();

void dropCourse();

void displayRegisteredCourses();

void displayProgress();

void displayFinalAdvice();

void determineStanding();

void calculateLimits();

void autoCompletePreviousSemesters();

void updateCredits(int *creditPointer, int value);

void clearInputBuffer();

int getCourseIndex(char code[]);

int isCompleted(char code[]);

int isRegistered(char code[]);

int checkPrerequisites(int index);

// =========================
// MAIN FUNCTION
// =========================

int main()
{
    initializeCourses();

    cout << "========================================\n";
    cout << "      UNIVERSITY ADVISOR SYSTEM\n";
    cout << "========================================\n";
    cout << "Press Enter to setup student profile\n";

    // FORCE PROFILE SETUP FIRST
    inputStudentProfile();

    int choice;

    do
    {
        displayMenu();

        cout << "\nEnter Choice: ";

        while (!(cin >> choice))
        {
            cin.clear();
            clearInputBuffer();

            cout << "Invalid Input. Enter Again: ";
        }

        switch (choice)
        {
        case 1:
            inputStudentProfile();
            break;

        case 2:
            displayAllCourses();
            break;

        case 3:
            showEligibleCourses();
            break;

        case 4:
            registerCourse();
            break;

        case 5:
            dropCourse();
            break;

        case 6:
            displayRegisteredCourses();
            break;

        case 7:
            displayProgress();
            break;

        case 8:
            displayFinalAdvice();
            break;

        case 0:
            cout << "\nExiting System...\n";
            break;

        default:
            cout << "\nInvalid Choice.\n";
        }

    } while (choice != 0);

    return 0;
}

// =========================
// INITIALIZE COURSES
// =========================

void initializeCourses()
{
    // SEMESTER 1

    strcpy(courseCodes[0], "PHY121");
    strcpy(courseTitles[0], "Applied Physics");
    courseSemester[0] = 1;
    courseCredits[0] = 4;
    strcpy(prereq1[0], "NONE");

    strcpy(courseCodes[1], "HUM100");
    strcpy(courseTitles[1], "English Composition");
    courseSemester[1] = 1;
    courseCredits[1] = 3;
    strcpy(prereq1[1], "NONE");

    strcpy(courseCodes[2], "CSC103");
    strcpy(courseTitles[2], "Programming Fundamentals");
    courseSemester[2] = 1;
    courseCredits[2] = 4;
    strcpy(prereq1[2], "NONE");

    // SEMESTER 2

    strcpy(courseCodes[3], "HUM103");
    strcpy(courseTitles[3], "Communication Skills");
    courseSemester[3] = 2;
    courseCredits[3] = 3;
    strcpy(prereq1[3], "HUM100");

    strcpy(courseCodes[4], "CSC241");
    strcpy(courseTitles[4], "Object Oriented Programming");
    courseSemester[4] = 2;
    courseCredits[4] = 4;
    strcpy(prereq1[4], "CSC103");

    strcpy(courseCodes[5], "CSC102");
    strcpy(courseTitles[5], "Discrete Structures");
    courseSemester[5] = 2;
    courseCredits[5] = 3;
    strcpy(prereq1[5], "NONE");

    // SEMESTER 3

    strcpy(courseCodes[6], "CSC211");
    strcpy(courseTitles[6], "Data Structures");
    courseSemester[6] = 3;
    courseCredits[6] = 4;
    strcpy(prereq1[6], "CSC103");

    strcpy(courseCodes[7], "CSC291");
    strcpy(courseTitles[7], "Software Engineering");
    courseSemester[7] = 3;
    courseCredits[7] = 3;
    strcpy(prereq1[7], "NONE");

    strcpy(courseCodes[8], "MTH104");
    strcpy(courseTitles[8], "Calculus");
    courseSemester[8] = 3;
    courseCredits[8] = 3;
    strcpy(prereq1[8], "NONE");

    // SEMESTER 4

    strcpy(courseCodes[9], "CSC270");
    strcpy(courseTitles[9], "Database Systems");
    courseSemester[9] = 4;
    courseCredits[9] = 4;
    strcpy(prereq1[9], "CSC211");

    strcpy(courseCodes[10], "CSC301");
    strcpy(courseTitles[10], "Algorithms");
    courseSemester[10] = 4;
    courseCredits[10] = 3;
    strcpy(prereq1[10], "CSC211");

    strcpy(courseCodes[11], "CSC340");
    strcpy(courseTitles[11], "Computer Networks");
    courseSemester[11] = 4;
    courseCredits[11] = 4;
    strcpy(prereq1[11], "NONE");

    // SEMESTER 5

    strcpy(courseCodes[12], "CSC462");
    strcpy(courseTitles[12], "Artificial Intelligence");
    courseSemester[12] = 5;
    courseCredits[12] = 4;
    strcpy(prereq1[12], "CSC102");

    strcpy(courseCodes[13], "CSC323");
    strcpy(courseTitles[13], "Operating Systems");
    courseSemester[13] = 5;
    courseCredits[13] = 4;
    strcpy(prereq1[13], "CSC211");

    strcpy(courseCodes[14], "CSC312");
    strcpy(courseTitles[14], "Theory of Automata");
    courseSemester[14] = 5;
    courseCredits[14] = 3;
    strcpy(prereq1[14], "CSC102");

    // SEMESTER 6

    strcpy(courseCodes[15], "CSC334");
    strcpy(courseTitles[15], "Parallel Computing");
    courseSemester[15] = 6;
    courseCredits[15] = 3;
    strcpy(prereq1[15], "CSC323");

    strcpy(courseCodes[16], "CSC410");
    strcpy(courseTitles[16], "Professional Practices");
    courseSemester[16] = 6;
    courseCredits[16] = 3;
    strcpy(prereq1[16], "NONE");

    // SEMESTER 7

    strcpy(courseCodes[17], "CSC441");
    strcpy(courseTitles[17], "Compiler Construction");
    courseSemester[17] = 7;
    courseCredits[17] = 3;
    strcpy(prereq1[17], "CSC312");

    strcpy(courseCodes[18], "CSC498");
    strcpy(courseTitles[18], "Senior Design Project I");
    courseSemester[18] = 7;
    courseCredits[18] = 2;

    strcpy(prereq1[18], "CSC241");
    strcpy(prereq2[18], "CSC270");
    strcpy(prereq3[18], "CSC291");
    strcpy(prereq4[18], "HUM103");

    // SEMESTER 8

    strcpy(courseCodes[19], "CSC499");
    strcpy(courseTitles[19], "Senior Design Project II");
    courseSemester[19] = 8;
    courseCredits[19] = 4;
    strcpy(prereq1[19], "CSC498");

    totalCourses = 20;
}

// =========================
// INPUT PROFILE
// =========================

void inputStudentProfile()
{
    clearInputBuffer();

    cout << "\nEnter Student Name: ";
    cin.getline(studentName, 50);

    cout << "Enter GPA: ";
    cin >> studentGPA;

    while (studentGPA < 0 || studentGPA > 4)
    {
        cout << "Invalid GPA. Enter Again: ";
        cin >> studentGPA;
    }
    

    cout << "Enter Current Semester (1-8): ";
    cin >> currentSemester;

    while (currentSemester < 1 || currentSemester > 8)
    {
        cout << "Invalid Semester. Enter Again: ";
        cin >> currentSemester;
    }

    completedSemesters = currentSemester - 1;

    autoCompletePreviousSemesters();
    cout << "Enter CGPA for completed semesters:\n";

for (int i = 1; i <= currentSemester - 1; i++)
{
    cout << "Semester " << i << " GPA: ";
    cin >> semesterGPA[i];

    while (semesterGPA[i] < 0 || semesterGPA[i] > 4)
    {
        cout << "Invalid GPA. Enter again: ";
        cin >> semesterGPA[i];
    }
}

    totalRegistered = 0;
    currentCredits = 0;

    calculateLimits();

    cout << "\nProfile Loaded Successfully.\n";
}

// =========================
// AUTO COMPLETE PREVIOUS
// =========================

void autoCompletePreviousSemesters()
{
    totalCompleted = 0;

    char choice;

    cout << "\n=====================================\n";
    cout << " ENTER COMPLETED COURSES\n";
    cout << "=====================================\n";

    for (int sem = 1; sem < currentSemester; sem++)
    {
        cout << "\n----- Semester " << sem << " -----\n";

        for (int i = 0; i < totalCourses; i++)
        {
            if (courseSemester[i] == sem)
            {
                cout << "\n"
                     << courseCodes[i]
                     << " - "
                     << courseTitles[i]
                     << endl;

                cout << "Completed? (Y/N): ";

                cin >> choice;

                while (choice != 'Y' &&
                       choice != 'y' &&
                       choice != 'N' &&
                       choice != 'n')
                {
                    cout << "Invalid Input. Enter Y or N: ";
                    cin >> choice;
                }

                if (choice == 'Y' || choice == 'y')
                {
                    strcpy(completedCourses[totalCompleted],
                           courseCodes[i]);

                    totalCompleted++;
                }
            }
        }
    }

    clearInputBuffer();
}

// =========================
// MENU
// =========================

void displayMenu()
{
    cout << "\n========================================\n";
    cout << "Student: " << studentName << endl;
    cout << "Semester: " << currentSemester << endl;
    cout << "========================================\n";

    cout << "1. Update Student Profile\n";
    cout << "2. View All Courses\n";
    cout << "3. View Eligible Courses\n";
    cout << "4. Register Course\n";
    cout << "5. Drop Course\n";
    cout << "6. View Registered Courses\n";
    cout << "7. View Degree Progress\n";
    cout << "8. Full Advisory Report\n";
    cout << "0. Exit\n";

    cout << "========================================\n";
}

// =========================
// DISPLAY COURSES
// =========================

void displayAllCourses()
{
    cout << "\n================ COURSE LIST ================\n";

    cout << left
         << setw(12) << "Code"
         << setw(35) << "Course"
         << setw(10) << "Semester"
         << setw(10) << "Credits"
         << endl;

    for (int i = 0; i < totalCourses; i++)
    {
        cout << left
             << setw(12) << courseCodes[i]
             << setw(35) << courseTitles[i]
             << setw(10) << courseSemester[i]
             << setw(10) << courseCredits[i]
             << endl;
    }
}

// =========================
// ELIGIBLE COURSES
// =========================

void showEligibleCourses()
{
    cout << "\n=========== ELIGIBLE COURSES ===========\n";

    for (int i = 0; i < totalCourses; i++)
    {
        if (courseSemester[i] == currentSemester)
        {
            cout << courseCodes[i]
                 << " - "
                 << courseTitles[i];

            if (checkPrerequisites(i))
            {
                cout << " [ELIGIBLE]";
            }
            else
            {
                cout << " [PREREQUISITE NOT MET]";
            }

            cout << endl;
        }
    }
}

// =========================
// CHECK COMPLETED
// =========================

int isCompleted(char code[])
{
    for (int i = 0; i < totalCompleted; i++)
    {
        if (strcmp(completedCourses[i], code) == 0)
        {
            return 1;
        }
    }

    return 0;
}

// =========================
// CHECK REGISTERED
// =========================

int isRegistered(char code[])
{
    for (int i = 0; i < totalRegistered; i++)
    {
        if (strcmp(registeredCourses[i], code) == 0)
        {
            return 1;
        }
    }

    return 0;
}

// =========================
// GET INDEX
// =========================

int getCourseIndex(char code[])
{
    for (int i = 0; i < totalCourses; i++)
    {
        if (strcmp(courseCodes[i], code) == 0)
        {
            return i;
        }
    }

    return -1;
}

// =========================
// CHECK PREREQUISITES
// =========================

int checkPrerequisites(int index)
{
    if (strcmp(prereq1[index], "NONE") == 0)
    {
        return 1;
    }

    if (!isCompleted(prereq1[index]))
    {
        return 0;
    }

    if (strlen(prereq2[index]) > 0)
    {
        if (!isCompleted(prereq2[index]))
        {
            return 0;
        }
    }

    if (strlen(prereq3[index]) > 0)
    {
        if (!isCompleted(prereq3[index]))
        {
            return 0;
        }
    }

    if (strlen(prereq4[index]) > 0)
    {
        if (!isCompleted(prereq4[index]))
        {
            return 0;
        }
    }

    return 1;
}

// =========================
// CALCULATE LIMITS
// =========================

void calculateLimits()
{
    if (studentGPA >= 3.5)
    {
        suggestedCredits = 18;
        maximumCredits = 21;
    }
    else if (studentGPA >= 2.5)
    {
        suggestedCredits = 15;
        maximumCredits = 18;
    }
    else
    {
        suggestedCredits = 12;
        maximumCredits = 15;
    }
}

// =========================
// POINTER FUNCTION
// =========================

void updateCredits(int *creditPointer, int value)
{
    *creditPointer += value;
}
// =========================
// SHOW COURSES
// =========================
void showAvailableCoursesForRegistration()
{
    cout << "\n=========== AVAILABLE COURSES ===========\n";

    for (int i = 0; i < totalCourses; i++)
    {
        // show current semester OR previous incomplete courses
        if (courseSemester[i] == currentSemester || courseSemester[i] < currentSemester)
        {
            cout << courseCodes[i]
                 << " - "
                 << courseTitles[i]
                 << " (Sem " << courseSemester[i] << ")";

            if (isRegistered(courseCodes[i]))
            {
                cout << " [ALREADY REGISTERED]";
            }
            else if (isCompleted(courseCodes[i]))
            {
                cout << " [COMPLETED]";
            }
            else if (courseSemester[i] < currentSemester)
            {
                cout << " [BACKLOG AVAILABLE]";
            }
            else if (checkPrerequisites(i))
            {
                cout << " [ELIGIBLE]";
            }
            else
            {
                cout << " [PREREQ NOT MET]";
            }

            cout << endl;
        }
    }
}

// =========================
// REGISTER COURSE
// =========================

void registerCourse()
{
    string line;

    showAvailableCoursesForRegistration();

    cout << "\nEnter Course Codes separated by space: ";
    cin.ignore();
    getline(cin, line);

    stringstream ss(line);
    string code;

    while (ss >> code)
    {
        char ccode[20];
        strcpy(ccode, code.c_str());

        int index = getCourseIndex(ccode);

        if (index == -1)
        {
            cout << "\n" << ccode << " -> Invalid Course Code";
            continue;
        }

        if (isRegistered(ccode))
        {
            cout << "\n" << ccode << " -> Already Registered";
            continue;
        }

        if (!checkPrerequisites(index))
        {
            cout << "\n" << ccode << " -> Prerequisite Not Met";
            continue;
        }

        if (totalRegistered >= MAX_REGISTERED)
        {
            cout << "\nCannot register more courses (limit reached)";
            break;
        }

        int newCredits = currentCredits + courseCredits[index];

        if (newCredits > maximumCredits)
        {
            cout << "\n" << ccode << " -> Would exceed max credits";
            continue;
        }

        strcpy(registeredCourses[totalRegistered], ccode);
        totalRegistered++;

        updateCredits(&currentCredits, courseCredits[index]);

        cout << "\n" << ccode << " -> Registered Successfully";
    }

    cout << "\n";
}
// =========================
// DROP COURSE
// =========================

void dropCourse()
{
    char code[20];

    cout << "\nEnter Course Code to Drop: ";
    cin >> code;

    clearInputBuffer();

    int found = -1;

    for (int i = 0; i < totalRegistered; i++)
    {
        if (strcmp(registeredCourses[i], code) == 0)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        cout << "Course Not Found.\n";
        return;
    }

    int index = getCourseIndex(code);

    updateCredits(&currentCredits,
                  -courseCredits[index]);

    for (int i = found; i < totalRegistered - 1; i++)
    {
        strcpy(registeredCourses[i],
               registeredCourses[i + 1]);
    }

    totalRegistered--;

    cout << "Course Dropped Successfully.\n";
}

// =========================
// REGISTERED COURSES
// =========================

void displayRegisteredCourses()
{
    cout << "\n=========== REGISTERED COURSES ===========\n";

    if (totalRegistered == 0)
    {
        cout << "No Courses Registered.\n";
    }
    else
    {
        for (int i = 0; i < totalRegistered; i++)
        {
            cout << i + 1
                 << ". "
                 << registeredCourses[i]
                 << endl;
        }
    }

    cout << "\nCurrent Credits: "
         << currentCredits
         << endl;

    cout << "Suggested Credits: "
         << suggestedCredits
         << endl;

    cout << "Maximum Credits: "
         << maximumCredits
         << endl;
}

// =========================
// DEGREE PROGRESS
// =========================

void displayProgress()
{
    cout << "\n=========== DEGREE PROGRESS ===========\n";

    

    // =========================
    // GPA TREND ANALYSIS
    // =========================

    cout << "\n=========== GPA TREND ===========\n";

    float prev = 0;
    bool improving = true, declining = true;

    for (int i = 1; i < currentSemester; i++)
    {
        cout << "Semester " << i << " GPA: " << semesterGPA[i] << endl;

        if (i > 1)
        {
            if (semesterGPA[i] < semesterGPA[i - 1])
                improving = false;

            if (semesterGPA[i] > semesterGPA[i - 1])
                declining = false;
        }
    }

    if (currentSemester > 2)
    {
        cout << "\nTrend Analysis: ";

        if (improving)
            cout << "CONSISTENT IMPROVEMENT\n";
        else if (declining)
            cout << "DECLINING PERFORMANCE\n";
        else
            cout << "MIXED PERFORMANCE\n";
    }
}

// =========================
// ACADEMIC STANDING
// =========================

void determineStanding()
{
    cout << "\nAcademic Standing: ";

    if (studentGPA < 2.0)
    {
        cout << "PROBATION\n";
    }
    else if (studentGPA >= 2.0 && studentGPA <= 2.3)
    {
        cout << "NEAR PROBATION\n";
    }
    else if (studentGPA >= 2.4 && studentGPA <= 2.9)
    {
        cout << "AVERAGE STANDING\n";
    }
    else
    {
        cout << "GOOD STANDING\n";
    }
}

// =========================
// FINAL REPORT
// =========================

void displayFinalAdvice()
{
    cout << "\n========================================\n";
    cout << "          FULL ADVISORY REPORT\n";
    cout << "========================================\n";

    cout << "Student Name: "
         << studentName
         << endl;

    cout << "Current Semester: "
         << currentSemester
         << endl;

    cout << "GPA: "
         << studentGPA
         << endl;

    determineStanding();

    cout << "\nRegistered Credits: "
         << currentCredits
         << endl;

    cout << "Suggested Credits: "
         << suggestedCredits
         << endl;

    cout << "Maximum Credits: "
         << maximumCredits
         << endl;
    cout << "\nAcademic Insight:\n";

float avgGPA = 0;
for (int i = 1; i < currentSemester; i++)
{
    avgGPA += semesterGPA[i];
}
avgGPA /= (currentSemester - 1);

cout << "Average Semester GPA: " << avgGPA << endl;
    if (currentCredits > maximumCredits)
    {
        cout << "\nWARNING: OVERLOADED SEMESTER\n";
    }

    if (studentGPA < 2.0)
    {
        cout << "Advice: Improve GPA before taking heavy load.\n";
    }
    else if (studentGPA >= 3.5)
    {
        cout << "Advice: Excellent Performance.\n";
    }
    else
    {
        cout << "Advice: Maintain Balanced Workload.\n";
    }

    if (currentSemester == 8)
    {
        cout << "\nGraduation Near.\n";
    }

    cout << "========================================\n";
}

// =========================
// CLEAR BUFFER
// =========================

void clearInputBuffer()
{
    cin.ignore(1000, '\n');
}