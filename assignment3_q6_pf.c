#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "members.dat"

typedef struct {
    int studentID;
    char fullName[100];
    char batch[50];              // CS, SE, Cyber Security, AI
    char membershipType[10];     // IEEE / ACM
    char regDate[20];            // YYYY-MM-DD
    char dob[20];                // YYYY-MM-DD
    char interest[10];           // IEEE / ACM / Both
} Student;

Student *database = NULL;
int studentCount = 0;

void loadDatabase(const char *filename);
void saveDatabase(const char *filename);
void addStudent(const char *filename);
void updateStudent(int studentID);
void deleteStudent(int studentID);
void displayAll();
int findStudent(int studentID);
void batchReport();


void loadDatabase(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return;

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

    studentCount = size / sizeof(Student);
    database = (Student*)malloc(size);

    if (database == NULL) {
        printf("Memory allocation failed!\n");
        fclose(fp);
        exit(1);
    }

    fread(database, sizeof(Student), studentCount, fp);
    fclose(fp);
}


void saveDatabase(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error opening file for writing!\n");
        return;
    }

    fwrite(database, sizeof(Student), studentCount, fp);
    fclose(fp);
}

int findStudent(int studentID) {
	int i;
    for (i = 0; i < studentCount; i++) {
        if (database[i].studentID == studentID)
            return i;
    }
    return -1;
}

void addStudent(const char *filename) {
    Student s;

    printf("Enter Student ID: ");
    scanf("%d", &s.studentID);

    if (findStudent(s.studentID) != -1) {
        printf("Error: Student ID already exists!\n");
        return;
    }

    printf("Enter Full Name: ");
    getchar();
    fgets(s.fullName, 100, stdin);
    s.fullName[strcspn(s.fullName, "\n")] = '\0';

    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    scanf("%s", s.batch);

    printf("Enter Membership Type (IEEE/ACM): ");
    scanf("%s", s.membershipType);

    printf("Enter Registration Date (YYYY-MM-DD): ");
    scanf("%s", s.regDate);

    printf("Enter Date of Birth (YYYY-MM-DD): ");
    scanf("%s", s.dob);

    printf("Interested In (IEEE/ACM/Both): ");
    scanf("%s", s.interest);

    database = realloc(database, (studentCount + 1) * sizeof(Student));
    database[studentCount++] = s;

    saveDatabase(filename);

    printf("Student registered successfully!\n");
}

void updateStudent(int studentID) {
    int index = findStudent(studentID);
    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    printf("Update Batch (CS/SE/Cyber Security/AI): ");
    scanf("%s", database[index].batch);

    printf("Update Membership Type (IEEE/ACM): ");
    scanf("%s", database[index].membershipType);

    saveDatabase(FILENAME);

    printf("Record updated successfully!\n");
}

void deleteStudent(int studentID) {
    int index = findStudent(studentID), i;
    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    for (i = index; i < studentCount - 1; i++) {
        database[i] = database[i + 1];
    }

    studentCount--;
    database = realloc(database, studentCount * sizeof(Student));

    saveDatabase(FILENAME);

    printf("Student deleted successfully!\n");
}

void displayAll() {
	int i;
    if (studentCount == 0) {
        printf("No records found.\n");
        return;
    }

    printf("\n---- ALL STUDENT RECORDS ----\n");
    for (i = 0; i < studentCount; i++) {
        printf("\nStudent ID: %d\n", database[i].studentID);
        printf("Name: %s\n", database[i].fullName);
        printf("Batch: %s\n", database[i].batch);
        printf("Membership: %s\n", database[i].membershipType);
        printf("Reg Date: %s\n", database[i].regDate);
        printf("DOB: %s\n", database[i].dob);
        printf("Interest: %s\n", database[i].interest);
    }
}

void batchReport() {
    char batch[50], membership[10], i;
    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    scanf("%s", batch);
    printf("Enter Membership Filter (IEEE/ACM/Both): ");
    scanf("%s", membership);

    printf("\n---- BATCH REPORT ----\n");
    for (i = 0; i < studentCount; i++) {
        if (strcmp(database[i].batch, batch) == 0 &&
            strcmp(database[i].membershipType, membership) == 0) 
        {
            printf("%d - %s\n", database[i].studentID, database[i].fullName);
        }
    }
}

int main() {
    loadDatabase(FILENAME);

    int choice, id;

    while (1) {
        printf("\n\n=== IEEE/ACM Membership Manager ===\n");
        printf("1. Register New Student\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. View All Students\n");
        printf("5. Batch-wise Report\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
			addStudent(FILENAME); 
			break;
            case 2: 
                printf("Enter Student ID to update: ");
                scanf("%d", &id);
                updateStudent(id);
                break;
            case 3:
                printf("Enter Student ID to delete: ");
                scanf("%d", &id);
                deleteStudent(id);
                break;
            case 4: 
			displayAll(); 
			break;
            case 5: 
			batchReport(); 
			break;
            case 6:
                saveDatabase(FILENAME);
                printf("Exiting program. Database saved.\n");
                return 0;
            default:
                printf("Invalid Option!\n");
        }
    }

    return 0;
}

