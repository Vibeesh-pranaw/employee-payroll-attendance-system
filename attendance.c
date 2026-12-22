/* attendance.c - Module 3: attendance */
#include "payroll.h"

#define ATT_FILE "attendance.txt"

Attendance *findAttendance(int id, int month, int year)
{
    int i;

    for (i = 0; i < attCount; i++)
        if (attendance[i].empId == id && attendance[i].month == month &&
            attendance[i].year == year)
            return &attendance[i];
    return NULL;
}

/* overall attendance percentage of one employee */
float calculateAttendance(int id)
{
    register int i;
    int present = 0, working = 0;

    for (i = 0; i < attCount; i++)
        if (attendance[i].empId == id) {
            present += attendance[i].presentDays;
            working += attendance[i].workingDays;
        }
    return working == 0 ? 0 : 100.0f * present / working;
}

void markAttendance(void)
{
    Attendance *a;
    int id, month, year;

    id = readInt("Employee ID: ", 1, 99999);
    if (findEmployee(id) == NULL) {
        printf("Employee not found.\n");
        return;
    }
    month = readInt("Month (1-12): ", 1, 12);
    year = readInt("Year: ", 2000, 2100);
    a = findAttendance(id, month, year);
    if (a == NULL) {
        if (attCount >= MAX_ATT) {
            printf("Attendance list is full.\n");
            return;
        }
        a = &attendance[attCount++];
    }
    a->empId = id;
    a->month = month;
    a->year = year;
    a->workingDays = readInt("Working days: ", 1, 31);
    a->presentDays = readInt("Present days: ", 0, a->workingDays);
    saveAttendance();
    printf("Attendance saved.\n");
}

void viewAttendance(void)
{
    int i, id;

    id = readInt("Employee ID: ", 1, 99999);
    if (findEmployee(id) == NULL) {
        printf("Employee not found.\n");
        return;
    }
    for (i = 0; i < attCount; i++)
        if (attendance[i].empId == id)
            printf("%02d/%d : %d of %d days\n", attendance[i].month,
                   attendance[i].year, attendance[i].presentDays,
                   attendance[i].workingDays);
    printf("Overall attendance: %.1f%%\n", calculateAttendance(id));
}

void saveAttendance(void)
{
    int i;
    FILE *fp = fopen(ATT_FILE, "w");

    if (fp == NULL) {
        printf("Could not save attendance.\n");
        return;
    }
    for (i = 0; i < attCount; i++)
        fprintf(fp, "%d %d %d %d %d\n", attendance[i].empId,
                attendance[i].month, attendance[i].year,
                attendance[i].workingDays, attendance[i].presentDays);
    fclose(fp);
}

void loadAttendance(void)
{
    Attendance a;
    FILE *fp = fopen(ATT_FILE, "r");

    if (fp == NULL)
        return;
    while (attCount < MAX_ATT &&
           fscanf(fp, "%d %d %d %d %d", &a.empId, &a.month, &a.year,
                  &a.workingDays, &a.presentDays) == 5)
        attendance[attCount++] = a;
    fclose(fp);
}
