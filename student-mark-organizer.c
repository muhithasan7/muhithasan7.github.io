#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100
#define NAME_LEN 50

struct Student {
    int roll;
    char name[NAME_LEN];
    float mark;
};

struct Student s[MAX];
int count = 0;

void readLine(char *buf, int size)
{
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput closed. Exiting.\n");
        exit(0);
    }
    if (strchr(buf, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(const char *msg, int min, int max)
{
    char buf[100], extra;
    int value;
    while (1) {
        printf("%s", msg);
        readLine(buf, sizeof(buf));
        if (sscanf(buf, "%d %c", &value, &extra) == 1 &&
            value >= min && value <= max)
            return value;
        printf("  Invalid! Enter a whole number from %d to %d.\n", min, max);
    }
}

float readMark(const char *msg)
{
    char buf[100], extra;
    float value;
    while (1) {
        printf("%s", msg);
        readLine(buf, sizeof(buf));
        if (sscanf(buf, "%f %c", &value, &extra) == 1 &&
            value >= 0 && value <= 100)
            return value;
        printf("  Invalid! Mark must be a number from 0 to 100.\n");
    }
}

void readName(char *name)
{
    int i, ok, letters;
    while (1) {
        printf("Enter name: ");
        readLine(name, NAME_LEN);
        ok = 1;
        letters = 0;
        for (i = 0; name[i] != '\0'; i++) {
            if (isalpha((unsigned char)name[i]))
                letters++;
            else if (name[i] != ' ' && name[i] != '.')
                ok = 0;
        }
        if (ok && letters > 0)
            return;
        printf("  Invalid! Use letters, spaces and dots only.\n");
    }
}

const char *grade(float m)
{
    if (m >= 80) return "A+";
    if (m >= 70) return "A";
    if (m >= 60) return "A-";
    if (m >= 50) return "B";
    if (m >= 40) return "C";
    if (m >= 33) return "D";
    return "F";
}

void printHeader(void)
{
    printf("\n%-8s %-25s %-8s %s\n", "Roll", "Name", "Mark", "Grade");
    printf("------------------------------------------------\n");
}

void printStudent(struct Student st)
{
    printf("%-8d %-25s %-8.2f %s\n", st.roll, st.name, st.mark, grade(st.mark));
}

int linearSearch(int roll)
{
    int i;
    for (i = 0; i < count; i++)
        if (s[i].roll == roll)
            return i;
    return -1;
}

void selectionSortByRoll(struct Student a[], int n)
{
    int i, j, min;
    struct Student temp;
    for (i = 0; i < n - 1; i++) {
        min = i;
        for (j = i + 1; j < n; j++)
            if (a[j].roll < a[min].roll)
                min = j;
        temp = a[i];
        a[i] = a[min];
        a[min] = temp;
    }
}

void bubbleSortByMark(struct Student a[], int n)
{
    int i, j, swapped;
    struct Student temp;
    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        for (j = 0; j < n - 1 - i; j++) {
            if (a[j].mark < a[j + 1].mark) {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped)
            break;
    }
}

int binarySearch(struct Student a[], int n, int roll)
{
    int low = 0, high = n - 1, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (a[mid].roll == roll)
            return mid;
        if (a[mid].roll < roll)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

void addStudent(void)
{
    int roll;
    if (count == MAX) {
        printf("List is full!\n");
        return;
    }
    roll = readInt("Enter roll (1-999999): ", 1, 999999);
    if (linearSearch(roll) != -1) {
        printf("This roll already exists!\n");
        return;
    }
    s[count].roll = roll;
    readName(s[count].name);
    s[count].mark = readMark("Enter mark (0-100): ");
    count++;
    printf("Student added successfully.\n");
}

void displayAll(void)
{
    int i;
    printHeader();
    for (i = 0; i < count; i++)
        printStudent(s[i]);
}

void sortByMark(void)
{
    int i, rank = 0;
    bubbleSortByMark(s, count);
    printf("\n%-6s %-8s %-25s %-8s %s\n", "Rank", "Roll", "Name", "Mark", "Grade");
    printf("------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        if (i == 0 || s[i].mark != s[i - 1].mark)
            rank = i + 1;
        printf("%-6d %-8d %-25s %-8.2f %s\n",
               rank, s[i].roll, s[i].name, s[i].mark, grade(s[i].mark));
    }
}

void topPerformers(void)
{
    struct Student copy[MAX];
    int n, i, rank = 0, shown = 0;
    n = readInt("How many top students to show? ", 1, count);
    memcpy(copy, s, count * sizeof(struct Student));
    bubbleSortByMark(copy, count);
    printf("\n=========== TOP PERFORMERS ===========\n");
    printf("%-6s %-8s %-25s %-8s %s\n", "Rank", "Roll", "Name", "Mark", "Grade");
    printf("------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        if (i == 0 || copy[i].mark != copy[i - 1].mark) {
            if (i >= n)
                break;
            rank = i + 1;
        }
        printf("%-6d %-8d %-25s %-8.2f %s\n",
               rank, copy[i].roll, copy[i].name, copy[i].mark, grade(copy[i].mark));
        shown++;
    }
    if (shown > n)
        printf("(Showing %d students because of tied marks)\n", shown);
}

void searchStudent(void)
{
    struct Student copy[MAX];
    int roll, pos;
    roll = readInt("Enter roll to search: ", 1, 999999);
    memcpy(copy, s, count * sizeof(struct Student));
    selectionSortByRoll(copy, count);
    pos = binarySearch(copy, count, roll);
    if (pos == -1) {
        printf("Student not found.\n");
    } else {
        printHeader();
        printStudent(copy[pos]);
    }
}

void updateMark(void)
{
    int pos = linearSearch(readInt("Enter roll to update: ", 1, 999999));
    if (pos == -1) {
        printf("Student not found.\n");
        return;
    }
    s[pos].mark = readMark("Enter new mark (0-100): ");
    printf("Mark updated.\n");
}

void deleteStudent(void)
{
    int i, pos = linearSearch(readInt("Enter roll to delete: ", 1, 999999));
    if (pos == -1) {
        printf("Student not found.\n");
        return;
    }
    for (i = pos; i < count - 1; i++)
        s[i] = s[i + 1];
    count--;
    printf("Student deleted.\n");
}

void statistics(void)
{
    int i, high = 0, low = 0, pass = 0;
    float sum = 0;
    for (i = 0; i < count; i++) {
        sum += s[i].mark;
        if (s[i].mark > s[high].mark) high = i;
        if (s[i].mark < s[low].mark) low = i;
        if (s[i].mark >= 33) pass++;
    }
    printf("\nTotal students : %d\n", count);
    printf("Average mark   : %.2f\n", sum / count);
    printf("Highest mark   : %.2f (%s)\n", s[high].mark, s[high].name);
    printf("Lowest mark    : %.2f (%s)\n", s[low].mark, s[low].name);
    printf("Passed: %d   Failed: %d\n", pass, count - pass);
}

int main(void)
{
    int choice;
    while (1) {
        printf("\n========================================\n");
        printf("         STUDENT MARK ORGANIZER\n");
        printf("========================================\n");
        printf("  1. Add Student\n");
        printf("  2. Display All Students\n");
        printf("  3. Search Student     (Binary Search)\n");
        printf("  4. Update Mark        (Linear Search)\n");
        printf("  5. Delete Student\n");
        printf("  6. Sort by Mark       (Bubble Sort)\n");
        printf("  7. Sort by Roll       (Selection Sort)\n");
        printf("  8. Statistics\n");
        printf("  9. Top Performers\n");
        printf("  0. Exit\n");
        printf("----------------------------------------\n");
        choice = readInt("Enter your choice: ", 0, 9);
        if (choice == 0) {
            printf("Thank you!\n");
            return 0;
        }
        if (choice != 1 && count == 0) {
            printf("No records yet. Please add a student first.\n");
            continue;
        }
        switch (choice) {
        case 1: addStudent(); break;
        case 2: displayAll(); break;
        case 3: searchStudent(); break;
        case 4: updateMark(); break;
        case 5: deleteStudent(); break;
        case 6: sortByMark(); break;
        case 7: selectionSortByRoll(s, count); displayAll(); break;
        case 8: statistics(); break;
        case 9: topPerformers(); break;
        }
    }
}
