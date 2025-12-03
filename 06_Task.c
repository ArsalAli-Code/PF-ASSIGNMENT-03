#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "members.dat"
#define INITIAL_CAPACITY 5

typedef struct
{
    int studentID;
    char fullName[100];
    char batch[20];
    char membership[10];
    char regDate[11];
    char dob[11];
    char interest[10];
} Student;

Student *students = NULL;
int numStudents = 0;
int capacity = 0;

void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void loadDatabase(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp) return;
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);
    int count = size / sizeof(Student);
    if (count == 0) { fclose(fp); return; }
    capacity = count > INITIAL_CAPACITY ? count * 2 : INITIAL_CAPACITY;
    students = malloc(capacity * sizeof(Student));
    if (!students) { printf("Memory allocation failed\n"); fclose(fp); exit(1); }
    fread(students, sizeof(Student), count, fp);
    numStudents = count;
    fclose(fp);
}

void saveDatabase(const char *filename)
{
    FILE *fp = fopen(filename, "wb");
    if (!fp) { printf("Failed to open file for writing\n"); return; }
    fwrite(students, sizeof(Student), numStudents, fp);
    fclose(fp);
}

int findStudentIndex(int studentID)
{
    for (int i = 0; i < numStudents; i++)
        if (students[i].studentID == studentID)
            return i;
    return -1;
}

void addStudent()
{
    Student s;
    printf("Enter Student ID: ");
    scanf("%d", &s.studentID);
    clearInputBuffer();

    if (findStudentIndex(s.studentID) != -1)
    {
        printf("Student ID already exists!\n");
        return;
    }

    printf("Enter Full Name: ");
    fgets(s.fullName, sizeof(s.fullName), stdin);
    s.fullName[strcspn(s.fullName, "\n")] = 0;

    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    fgets(s.batch, sizeof(s.batch), stdin);
    s.batch[strcspn(s.batch, "\n")] = 0;

    printf("Enter Membership Type (IEEE/ACM): ");
    fgets(s.membership, sizeof(s.membership), stdin);
    s.membership[strcspn(s.membership, "\n")] = 0;

    printf("Enter Registration Date (YYYY-MM-DD): ");
    fgets(s.regDate, sizeof(s.regDate), stdin);
    s.regDate[strcspn(s.regDate, "\n")] = 0;

    printf("Enter Date of Birth (YYYY-MM-DD): ");
    fgets(s.dob, sizeof(s.dob), stdin);
    s.dob[strcspn(s.dob, "\n")] = 0;

    printf("Enter Interest (IEEE/ACM/Both): ");
    fgets(s.interest, sizeof(s.interest), stdin);
    s.interest[strcspn(s.interest, "\n")] = 0;

    if (numStudents >= capacity)
    {
        capacity = capacity == 0 ? INITIAL_CAPACITY : capacity * 2;
        Student *temp = realloc(students, capacity * sizeof(Student));
        if (!temp) { printf("Memory allocation failed\n"); exit(1); }
        students = temp;
    }
    students[numStudents++] = s;
    saveDatabase(FILE_NAME);
    printf("Student added successfully.\n");
}

void updateStudent()
{
    int id;
    printf("Enter Student ID to update: ");
    scanf("%d", &id);
    clearInputBuffer();
    int idx = findStudentIndex(id);
    if (idx == -1) { printf("Student not found.\n"); return; }

    printf("Enter new Batch (CS/SE/Cyber Security/AI): ");
    fgets(students[idx].batch, sizeof(students[idx].batch), stdin);
    students[idx].batch[strcspn(students[idx].batch, "\n")] = 0;

    printf("Enter new Membership Type (IEEE/ACM): ");
    fgets(students[idx].membership, sizeof(students[idx].membership), stdin);
    students[idx].membership[strcspn(students[idx].membership, "\n")] = 0;

    saveDatabase(FILE_NAME);
    printf("Student updated successfully.\n");
}

void deleteStudent()
{
    int id;
    printf("Enter Student ID to delete: ");
    scanf("%d", &id);
    clearInputBuffer();
    int idx = findStudentIndex(id);
    if (idx == -1) { printf("Student not found.\n"); return; }

    for (int i = idx; i < numStudents - 1; i++)
        students[i] = students[i + 1];
    numStudents--;
    saveDatabase(FILE_NAME);
    printf("Student deleted successfully.\n");
}

void viewAllStudents()
{
    if (numStudents == 0) { printf("No students found.\n"); return; }
    printf("ID\tName\tBatch\tMembership\tRegDate\tDOB\tInterest\n");
    for (int i = 0; i < numStudents; i++)
        printf("%d\t%s\t%s\t%s\t%s\t%s\t%s\n",
               students[i].studentID,
               students[i].fullName,
               students[i].batch,
               students[i].membership,
               students[i].regDate,
               students[i].dob,
               students[i].interest);
}

void batchReport()
{
    char batch[20], membership[10];
    clearInputBuffer();
    printf("Enter Batch to report (CS/SE/Cyber Security/AI): ");
    fgets(batch, sizeof(batch), stdin);
    batch[strcspn(batch, "\n")] = 0;

    printf("Enter Membership to report (IEEE/ACM/Both): ");
    fgets(membership, sizeof(membership), stdin);
    membership[strcspn(membership, "\n")] = 0;

    int found = 0;
    printf("ID\tName\tBatch\tMembership\tRegDate\tDOB\tInterest\n");
    for (int i = 0; i < numStudents; i++)
        if (strcmp(students[i].batch, batch) == 0 &&
           (strcmp(students[i].interest, membership) == 0 || strcmp(membership, "Both") == 0))
        {
            printf("%d\t%s\t%s\t%s\t%s\t%s\t%s\n",
                   students[i].studentID,
                   students[i].fullName,
                   students[i].batch,
                   students[i].membership,
                   students[i].regDate,
                   students[i].dob,
                   students[i].interest);
            found = 1;
        }
    if (!found) printf("No matching records found.\n");
}

int main()
{
    loadDatabase(FILE_NAME);
    int choice;
    while (1)
    {
        printf("\n1-Add Student 2-Update Student 3-Delete Student 4-View All 5-Batch Report 6-Exit\nChoice: ");
        scanf("%d", &choice);
        clearInputBuffer();
        switch (choice)
        {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: viewAllStudents(); break;
            case 5: batchReport(); break;
            case 6: free(students); exit(0);
            default: printf("Invalid choice.\n");
        }
    }
    return 0;
}
