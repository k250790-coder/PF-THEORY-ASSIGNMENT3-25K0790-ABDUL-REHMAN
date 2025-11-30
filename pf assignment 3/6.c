#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int studentID;
    char fullName[100];
    char batch[30];
    char membershipType[10];
    char registrationDate[11];
    char dateOfBirth[11];
    char interest[10];
} Student;

void freeMemory(Student **arr) {
    if(*arr) {
        free(*arr);
        *arr = NULL;
    }
}

int loadDatabase(const char *filename, Student **arr, int *count, int *capacity) {
    FILE *fp = fopen(filename, "rb");
    if(!fp) {
        *arr = NULL;
        *count = 0;
        *capacity = 0;
        return 0;
    }
    size_t n;
    if(fread(&n, sizeof(size_t), 1, fp) != 1) {
        fclose(fp);
        *arr = NULL;
        *count = 0;
        *capacity = 0;
        return 0;
    }
    if(n == 0) {
        *arr = NULL;
        *count = 0;
        *capacity = 0;
        fclose(fp);
        return 0;
    }
    *arr = malloc(n * sizeof(Student));
    if(!*arr) {
        fclose(fp);
        *count = 0;
        *capacity = 0;
        return -1;
    }
    if(fread(*arr, sizeof(Student), n, fp) != n) {
        free(*arr);
        *arr = NULL;
        *count = 0;
        *capacity = 0;
        fclose(fp);
        return -1;
    }
    *count = (int)n;
    *capacity = *count;
    fclose(fp);
    return 1;
}

int saveDatabase(const char *filename, Student *arr, int count) {
    FILE *fp = fopen(filename, "wb");
    if(!fp) return 0;
    size_t n = (size_t)count;
    if(fwrite(&n, sizeof(size_t), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }
    if(n > 0) {
        if(fwrite(arr, sizeof(Student), n, fp) != n) {
            fclose(fp);
            return 0;
        }
    }
    fclose(fp);
    return 1;
}

int findStudentIndex(Student *arr, int count, int studentID) {
    int i;
    for(i = 0; i < count; i++) {
        if(arr[i].studentID == studentID) return i;
    }
    return -1;
}

int ensureCapacity(Student **arr, int *capacity, int minNeeded) {
    if(*capacity >= minNeeded) return 1;
    int newCap = (*capacity == 0) ? 4 : (*capacity * 2);
    while(newCap < minNeeded) newCap *= 2;
    Student *tmp = realloc(*arr, newCap * sizeof(Student));
    if(!tmp) return 0;
    *arr = tmp;
    *capacity = newCap;
    return 1;
}

int addStudent(Student **arr, int *count, int *capacity, Student s, const char *filename) {
    if(findStudentIndex(*arr, *count, s.studentID) != -1) return 0;
    if(!ensureCapacity(arr, capacity, *count + 1)) return 0;
    (*arr)[*count] = s;
    (*count)++;
    if(!saveDatabase(filename, *arr, *count)) return -1;
    return 1;
}

int updateStudent(Student *arr, int count, int studentID, const char *filename) {
    int idx = findStudentIndex(arr, count, studentID);
    if(idx == -1) return 0;
    printf("Current Batch: %s\n", arr[idx].batch);
    printf("Enter new batch (CS/SE/Cyber Security/AI): ");
    char buf[30];
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if(strlen(buf) > 0) strcpy(arr[idx].batch, buf);
    printf("Current Membership Type: %s\n", arr[idx].membershipType);
    printf("Enter new membership type (IEEE/ACM): ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if(strlen(buf) > 0) strcpy(arr[idx].membershipType, buf);
    if(!saveDatabase(filename, arr, count)) return -1;
    return 1;
}

int deleteStudent(Student **arr, int *count, int *capacity, int studentID, const char *filename) {
    int idx = findStudentIndex(*arr, *count, studentID);
    if(idx == -1) return 0;
    int i;
    for(i = idx; i < (*count) - 1; i++) (*arr)[i] = (*arr)[i + 1];
    (*count)--;
    if(!saveDatabase(filename, *arr, *count)) return -1;
    return 1;
}

void displayAllStudents(Student *arr, int count) {
    if(count == 0) {
        printf("No records found.\n");
        return;
    }
    int i;
    printf("\nID\tName\t\tBatch\t\tType\tRegDate\tDOB\tInterest\n");
    for(i = 0; i < count; i++) {
        printf("%d\t%s\t%s\t%s\t%s\t%s\t%s\n", arr[i].studentID, arr[i].fullName, arr[i].batch, arr[i].membershipType, arr[i].registrationDate, arr[i].dateOfBirth, arr[i].interest);
    }
}

void generateBatchReport(Student *arr, int count) {
    char batch[30], type[10];
    printf("Enter batch (CS/SE/Cyber Security/AI): ");
    fgets(batch, sizeof(batch), stdin);
    batch[strcspn(batch, "\n")] = '\0';
    printf("Enter membership type (IEEE/ACM/Both): ");
    fgets(type, sizeof(type), stdin);
    type[strcspn(type, "\n")] = '\0';
    int i;
    int found = 0;
    for(i = 0; i < count; i++) {
        int matchBatch = (strcmp(arr[i].batch, batch) == 0);
        int matchType = (strcmp(type, "Both") == 0) || (strcmp(arr[i].membershipType, type) == 0);
        if(matchBatch && matchType) {
            if(!found) {
                printf("\nReport:\n");
                printf("ID\tName\tBatch\tType\tRegDate\tDOB\tInterest\n");
            }
            printf("%d\t%s\t%s\t%s\t%s\t%s\t%s\n", arr[i].studentID, arr[i].fullName, arr[i].batch, arr[i].membershipType, arr[i].registrationDate, arr[i].dateOfBirth, arr[i].interest);
            found = 1;
        }
    }
    if(!found) printf("No matching records.\n");
}

void addStudentInteractive(Student **arr, int *count, int *capacity, const char *filename) {
    Student s;
    printf("Enter Student ID: ");
    scanf("%d", &s.studentID);
    getchar();
    if(findStudentIndex(*arr, *count, s.studentID) != -1) {
        printf("Student ID already exists.\n");
        return;
    }
    printf("Enter Full Name: ");
    fgets(s.fullName, sizeof(s.fullName), stdin);
    s.fullName[strcspn(s.fullName, "\n")] = '\0';
    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    fgets(s.batch, sizeof(s.batch), stdin);
    s.batch[strcspn(s.batch, "\n")] = '\0';
    printf("Enter Membership Type (IEEE/ACM): ");
    fgets(s.membershipType, sizeof(s.membershipType), stdin);
    s.membershipType[strcspn(s.membershipType, "\n")] = '\0';
    printf("Enter Registration Date (YYYY-MM-DD): ");
    fgets(s.registrationDate, sizeof(s.registrationDate), stdin);
    s.registrationDate[strcspn(s.registrationDate, "\n")] = '\0';
    printf("Enter Date of Birth (YYYY-MM-DD): ");
    fgets(s.dateOfBirth, sizeof(s.dateOfBirth), stdin);
    s.dateOfBirth[strcspn(s.dateOfBirth, "\n")] = '\0';
    printf("Enter Interest (IEEE/ACM/Both): ");
    fgets(s.interest, sizeof(s.interest), stdin);
    s.interest[strcspn(s.interest, "\n")] = '\0';
    int res = addStudent(arr, count, capacity, s, filename);
    if(res == 1) printf("Student added and saved.\n");
    else if(res == 0) printf("Student with this ID already exists.\n");
    else printf("Error saving student.\n");
}

void updateStudentInteractive(Student *arr, int count, const char *filename) {
    int id;
    printf("Enter Student ID to update: ");
    scanf("%d", &id);
    getchar();
    int res = updateStudent(arr, count, id, filename);
    if(res == 1) printf("Student updated and saved.\n");
    else if(res == 0) printf("Student not found.\n");
    else printf("Error saving updates.\n");
}

void deleteStudentInteractive(Student **arr, int *count, int *capacity, const char *filename) {
    int id;
    printf("Enter Student ID to delete: ");
    scanf("%d", &id);
    getchar();
    int res = deleteStudent(arr, count, capacity, id, filename);
    if(res == 1) printf("Student deleted and saved.\n");
    else if(res == 0) printf("Student not found.\n");
    else printf("Error saving deletion.\n");
}

void stressTest(Student **arr, int *count, int *capacity, const char *filename) {
    int i;
    for(i = 1; i <= 25; i++) {
        Student s;
        s.studentID = 1000 + i;
        snprintf(s.fullName, sizeof(s.fullName), "Student%d", i);
        if(i % 4 == 0) strcpy(s.batch, "AI");
        else if(i % 4 == 1) strcpy(s.batch, "CS");
        else if(i % 4 == 2) strcpy(s.batch, "SE");
        else strcpy(s.batch, "Cyber Security");
        if(i % 3 == 0) strcpy(s.membershipType, "ACM");
        else strcpy(s.membershipType, "IEEE");
        snprintf(s.registrationDate, sizeof(s.registrationDate), "2025-11-%02d", (i%28)+1);
        snprintf(s.dateOfBirth, sizeof(s.dateOfBirth), "2001-01-%02d", (i%28)+1);
        if(i % 2 == 0) strcpy(s.interest, "Both");
        else strcpy(s.interest, "IEEE");
        addStudent(arr, count, capacity, s, filename);
    }
    for(i = 0; i < 7; i++) {
        int id = 1000 + (rand() % 25) + 1;
        deleteStudent(arr, count, capacity, id, filename);
    }
    for(i = 0; i < 5; i++) {
        int id = 1000 + (rand() % 25) + 1;
        int idx = findStudentIndex(*arr, *count, id);
        if(idx != -1) {
            strcpy((*arr)[idx].batch, "AI");
            strcpy((*arr)[idx].membershipType, "IEEE");
        }
    }
    saveDatabase(filename, *arr, *count);
    printf("Stress test completed. Records now: %d\n", *count);
}

int main() {
    Student *students = NULL;
    int count = 0;
    int capacity = 0;
    const char *filename = "members.dat";
    int res = loadDatabase(filename, &students, &count, &capacity);
    if(res == -1) {
        printf("Error loading database. Exiting.\n");
        return 1;
    }
    int choice;
    do {
        printf("\n1. Register new student\n");
        printf("2. Update student (batch/membership)\n");
        printf("3. Delete student\n");
        printf("4. View all registrations\n");
        printf("5. Generate batch-wise report\n");
        printf("6. Stress test (auto add/update/delete)\n");
        printf("7. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);
        getchar();
        if(choice == 1) addStudentInteractive(&students, &count, &capacity, filename);
        else if(choice == 2) updateStudentInteractive(students, count, filename);
        else if(choice == 3) deleteStudentInteractive(&students, &count, &capacity, filename);
        else if(choice == 4) displayAllStudents(students, count);
        else if(choice == 5) generateBatchReport(students, count);
        else if(choice == 6) stressTest(&students, &count, &capacity, filename);
        else if(choice == 7) {
            if(!saveDatabase(filename, students, count)) printf("Error saving before exit.\n");
            freeMemory(&students);
            printf("Goodbye.\n");
        }
        else printf("Invalid choice\n");
    } while(choice != 7);
    return 0;
}
