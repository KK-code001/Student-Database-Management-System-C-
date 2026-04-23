#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_NAME_LEN 50
#define DATA_FILE    "students.txt"
#define TEMP_FILE    "temp.txt"

typedef struct {
    int   id;
    char  name[MAX_NAME_LEN];
    float marks;
}Student;

void displayMenu(void);
void clearInputBuffer(void);
int readInt(const char *prompt, int *out);
int readFloat(const char *prompt, float *out);
void readString(const char *prompt, char *buf, int maxLen);
void printStudentHeader(void);
void printStudentRow(const Student *s);
void pressEnterToContinue(void);
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);
void sortStudentsByMarks(void);
void displayTopper(void);
void exportToTextFile(void);
static int idExists(int id);
static int readRecord(FILE *fp, Student *s);
static void writeRecord(FILE *fp, const Student *s);
static Student *loadAll(int *outCount);
static int cmpByMarksDesc(const void *a, const void *b);

/* --- Main Function --- */
int main(void) {
    int choice;
    while (1) {
        displayMenu();
        if (!readInt("", &choice)) {
            printf("[!] Please enter a valid number.\n");
            continue;
        }
        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: sortStudentsByMarks(); break;
            case 7: displayTopper(); break;
            case 8: exportToTextFile(); break;
            case 9:
                printf("\nGoodbye! All data has been saved to %s.\n", DATA_FILE);
                exit(0);
            default:
                printf("[!] Invalid choice. Please select 1-9.\n");
                break;
        }
    }
    return 0;
}

/* --- Utility Functions --- */
void displayMenu(void) {
    printf("\n");
    printf("STUDENT DATABASE MANAGEMENT SYSTEM\n");
    printf("1. Add Student\n");
    printf("2. Display Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Delete Student\n");
    printf("6. Sort Students by Marks\n");
    printf("7. Display Topper\n");
    printf("8. Export to Text File\n");
    printf("9. Exit\n");
    printf("Enter choice: ");
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readInt(const char *prompt, int *out) {
    char buf[64];
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;
    char *end;
    long val = strtol(buf, &end, 10);
    if (end == buf || (*end != '\n' && *end != '\0' && !isspace((unsigned char)*end))) {
        printf("[!] Invalid integer input.\n");
        return 0;
    }
    *out = (int)val;
    return 1;
}

int readFloat(const char *prompt, float *out) {
    char buf[64];
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;
    char *end;
    float val = strtof(buf, &end);
    if (end == buf || (*end != '\n' && *end != '\0' && !isspace((unsigned char)*end))) {
        printf("[!] Invalid numeric input.\n");
        return 0;
    }
    *out = val;
    return 1;
}

void readString(const char *prompt, char *buf, int maxLen) {
    printf("%s", prompt);
    if (fgets(buf, maxLen, stdin) != NULL) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
    }
}

void printStudentHeader(void) {
    printf("\n+--------+----------------------------------+--------+\n");
    printf("| %-6s | %-32s | %-6s |\n", "ID", "Name", "Marks");
    printf("+--------+----------------------------------+--------+\n");
}

void printStudentRow(const Student *s) {
    printf("| %-6d | %-32s | %-6.2f |\n", s->id, s->name, s->marks);
}

void pressEnterToContinue(void) {
    printf("\nPress Enter to continue...");
    clearInputBuffer();
}

static int readRecord(FILE *fp, Student *s) {
    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') line[len - 1] = '\0';
        if (strlen(line) == 0) continue;
        char *tok1 = strtok(line, "|");   
        char *tok2 = strtok(NULL, "|");   
        char *tok3 = strtok(NULL, "|"); 
        if (tok1 == NULL || tok2 == NULL || tok3 == NULL) continue;
        s->id = atoi(tok1);
        strncpy(s->name, tok2, MAX_NAME_LEN - 1);
        s->name[MAX_NAME_LEN - 1] = '\0';
        s->marks = (float)atof(tok3);
        return 1;
    }
    return 0; 
}
static void writeRecord(FILE *fp, const Student *s) {
    fprintf(fp, "%d|%s|%.2f\n", s->id, s->name, s->marks);
}

static int idExists(int id) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) return 0;
    Student s;
    while (readRecord(fp, &s)) {
        if (s.id == id) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void addStudent(void) {
    Student s;
    printf("\n--- Add New Student ---\n");
    if (!readInt("Enter Student ID : ", &s.id)) return;
    if (s.id <= 0) {
        printf("[!] ID must be a positive integer.\n");
        return;
    }
    if (idExists(s.id)) {
        printf("[!] A student with ID %d already exists.\n", s.id);
        return;
    }
    readString("Enter Student Name: ", s.name, MAX_NAME_LEN);
    if (strlen(s.name) == 0) {
        printf("[!] Name cannot be empty.\n");
        return;
    }
    if (!readFloat("Enter Marks (0-100): ", &s.marks)) return;
    if (s.marks < 0.0f || s.marks > 100.0f) {
        printf("[!] Marks must be between 0 and 100.\n");
        return;
    }
    FILE *fp = fopen(DATA_FILE, "a");
    if (fp == NULL) {
        printf("[!] Error: Could not open %s for writing.\n", DATA_FILE);
        return;
    }
    writeRecord(fp, &s);
    fclose(fp);
    printf("[+] Student added successfully (ID: %d).\n", s.id);
}

void displayStudents(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        printf("\n[!] No records found. The database file does not exist yet.\n");
        return;
    }
    Student s;
    int count = 0;
    printStudentHeader();
    while (readRecord(fp, &s)) {
        printStudentRow(&s);
        count++;
    }
    printf("+--------+----------------------------------+--------+\n");
    fclose(fp);
    if (count == 0) printf("[!] The database is empty.\n");
    else printf("Total records: %d\n", count);
}

void searchStudent(void) {
    int id;
    printf("\n--- Search Student ---\n");
    if (!readInt("Enter Student ID to search: ", &id)) return;
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        printf("[!] Database file not found.\n");
        return;
    }
    Student s;
    int found = 0;
    while (readRecord(fp, &s)) {
        if (s.id == id) {
            printStudentHeader();
            printStudentRow(&s);
            printf("+--------+----------------------------------+--------+\n");
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) printf("[!] Student with ID %d not found.\n", id);
}

void updateStudent(void) {
    int id;
    printf("\n--- Update Student ---\n");
    if (!readInt("Enter Student ID to update: ", &id)) return;
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        printf("[!] Database file not found.\n");
        return;
    }
    Student s;
    int count = 0, targetIdx = -1;
    int capacity = 16;
    Student *arr = (Student *)malloc(capacity * sizeof(Student));
    if (arr == NULL) {
        printf("[!] Memory allocation failed.\n");
        fclose(fp);
        return;
    }
    while (readRecord(fp, &s)) {
        if (count >= capacity) {
            capacity *= 2;
            arr = (Student *)realloc(arr, capacity * sizeof(Student));
            if (arr == NULL) {
                printf("[!] Memory allocation failed.\n");
                fclose(fp);
                return;
            }
        }
        arr[count] = s;
        if (s.id == id) targetIdx = count;
        count++;
    }
    fclose(fp);

    if (targetIdx == -1) {
        printf("[!] Student with ID %d not found.\n", id);
        free(arr);
        return;
    }

    printf("Current record:\n");
    printStudentHeader();
    printStudentRow(&arr[targetIdx]);
    printf("+--------+----------------------------------+--------+\n");

    char newName[MAX_NAME_LEN];
    readString("Enter new name (or press Enter to keep): ", newName, MAX_NAME_LEN);
    if (strlen(newName) > 0) strncpy(arr[targetIdx].name, newName, MAX_NAME_LEN - 1);

    char marksBuf[64];
    readString("Enter new marks (or press Enter to keep): ", marksBuf, sizeof(marksBuf));
    if (strlen(marksBuf) > 0) {
        float m = strtof(marksBuf, NULL);
        if (m < 0.0f || m > 100.0f) {
            printf("[!] Invalid marks. Update cancelled.\n");
            free(arr);
            return;
        }
        arr[targetIdx].marks = m;
    }
    fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("[!] Error: Could not open file for writing.\n");
        free(arr);
        return;
    }
    for (int i = 0; i < count; i++) {
        writeRecord(fp, &arr[i]);
    }
    fclose(fp);
    free(arr);
    printf("[+] Student record updated successfully.\n");
}

void deleteStudent(void) {
    int id;
    printf("\n--- Delete Student ---\n");
    if (!readInt("Enter Student ID to delete: ", &id)) return;
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        printf("[!] Database file not found.\n");
        return;
    }
    FILE *tmp = fopen(TEMP_FILE, "w");
    if (tmp == NULL) {
        printf("[!] Error: Could not create temporary file.\n");
        fclose(fp);
        return;
    }
    Student s;
    int found = 0;
    while (readRecord(fp, &s)) {
        if (s.id == id) found = 1;
        else writeRecord(tmp, &s);
    }
    fclose(fp);
    fclose(tmp);
    if (!found) {
        printf("[!] Student with ID %d not found.\n", id);
        remove(TEMP_FILE);
        return;
    }
    remove(DATA_FILE);
    rename(TEMP_FILE, DATA_FILE);
    printf("[+] Student with ID %d deleted successfully.\n", id);
}

static Student *loadAll(int *outCount) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        *outCount = 0;
        return NULL;
    }

    int capacity = 16;
    int count = 0;
    Student *arr = (Student *)malloc(capacity * sizeof(Student));
    if (arr == NULL) {
        printf("[!] Memory allocation failed.\n");
        fclose(fp);
        *outCount = 0;
        return NULL;
    }

    Student s;
    while (readRecord(fp, &s)) {
        if (count >= capacity) {
            capacity *= 2;
            arr = (Student *)realloc(arr, capacity * sizeof(Student));
            if (arr == NULL) {
                printf("[!] Memory allocation failed.\n");
                fclose(fp);
                *outCount = 0;
                return NULL;
            }
        }
        arr[count++] = s;
    }
    fclose(fp);

    if (count == 0) {
        free(arr);
        *outCount = 0;
        return NULL;
    }

    *outCount = count;
    return arr;
}

static int cmpByMarksDesc(const void *a, const void *b) {
    float ma = ((const Student *)a)->marks;
    float mb = ((const Student *)b)->marks;
    if (mb > ma) return 1;
    if (mb < ma) return -1;
    return 0;
}

void sortStudentsByMarks(void) {
    int count;
    Student *arr = loadAll(&count);
    if (arr == NULL || count == 0) {
        printf("\n[!] No records to sort.\n");
        free(arr);
        return;
    }
    qsort(arr, count, sizeof(Student), cmpByMarksDesc);
    printf("\n--- Students Sorted by Marks (Descending) ---\n");
    printStudentHeader();
    for (int i = 0; i < count; i++) printStudentRow(&arr[i]);
    printf("+--------+----------------------------------+--------+\n");
    printf("Total records: %d\n", count);
    free(arr);
}

void displayTopper(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        printf("\n[!] No records found.\n");
        return;
    }
    Student s, topper;
    int found = 0;
    while (readRecord(fp, &s)) {
        if (!found || s.marks > topper.marks) {
            topper = s;
            found = 1;
        }
    }
    fclose(fp);
    if (!found) {
        printf("\n[!] The database is empty.\n");
        return;
    }
    printf("\n--- Topper ---\n");
    printStudentHeader();
    printStudentRow(&topper);
    printf("+--------+----------------------------------+--------+\n");
}

void exportToTextFile(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        printf("\n[!] No records to export.\n");
        return;
    }
    FILE *out = fopen("students_export.txt", "w");
    if (out == NULL) {
        printf("[!] Error: Could not create export file.\n");
        fclose(fp);
        return;
    }
    fprintf(out, "+--------+----------------------------------+--------+\n");
    fprintf(out, "| %-6s | %-32s | %-6s |\n", "ID", "Name", "Marks");
    fprintf(out, "+--------+----------------------------------+--------+\n");
    Student s;
    int count = 0;
    while (readRecord(fp, &s)) {
        fprintf(out, "| %-6d | %-32s | %-6.2f |\n", s.id, s.name, s.marks);
        count++;
    }
    fprintf(out, "+--------+----------------------------------+--------+\n");
    fprintf(out, "Total records: %d\n", count);
    fclose(fp);
    fclose(out);
    printf("[+] Exported %d record(s) to students_export.txt\n", count);
}
