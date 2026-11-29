#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char gender[15];
    char disease[50];
    char doctor[50];
};

void addPatient();
void viewPatients();
void searchPatient();
void deletePatient();

const char *FILE_NAME = "patients.dat";

int main() {
    int choice;

    while (1) {
        printf("\n========================================\n");
        printf("    HOSPITAL PATIENT RECORD SYSTEM      \n");
        printf("========================================\n");
        printf("1. Add New Patient Record\n");
        printf("2. View All Patient Records\n");
        printf("3. Search Patient by ID\n");
        printf("4. Discharge (Delete) Patient Record\n");
        printf("5. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                addPatient();
                break;
            case 2:
                viewPatients();
                break;
            case 3:
                searchPatient();
                break;
            case 4:
                deletePatient();
                break;
            case 5:
                printf("\nExiting system. Goodbye!\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please select between 1 and 5.\n");
        }
    }
    return 0;
}

void addPatient() {
    FILE *fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    struct Patient p;
    printf("\n--- Add New Patient ---\n");
    printf("Enter Patient ID: ");
    scanf("%d", &p.id);
    getchar(); // Consume newline left by scanf

    printf("Enter Full Name: ");
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = 0; // Remove trailing newline

    printf("Enter Age: ");
    scanf("%d", &p.age);
    getchar();

    printf("Enter Gender (M/F/Other): ");
    fgets(p.gender, sizeof(p.gender), stdin);
    p.gender[strcspn(p.gender, "\n")] = 0;

    printf("Enter Disease/Diagnosis: ");
    fgets(p.disease, sizeof(p.disease), stdin);
    p.disease[strcspn(p.disease, "\n")] = 0;

    printf("Enter Assigned Doctor: ");
    fgets(p.doctor, sizeof(p.doctor), stdin);
    p.doctor[strcspn(p.doctor, "\n")] = 0;

    fwrite(&p, sizeof(struct Patient), 1, fp);
    fclose(fp);

    printf("\n[Success] Patient record saved!\n");
}

void viewPatients() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nNo records found! Add a patient first.\n");
        return;
    }

    struct Patient p;
    int count = 0;

    printf("\n=========================================================================================\n");
    printf("%-6s %-20s %-5s %-8s %-20s %-20s\n", "ID", "Name", "Age", "Gender", "Disease", "Doctor");
    printf("=========================================================================================\n");

    while (fread(&p, sizeof(struct Patient), 1, fp)) {
        printf("%-6d %-20s %-5d %-8s %-20s %-20s\n", 
               p.id, p.name, p.age, p.gender, p.disease, p.doctor);
        count++;
    }

    if (count == 0) {
        printf("No patient records available.\n");
    }
    printf("=========================================================================================\n");
    fclose(fp);
}

void searchPatient() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    int searchId, found = 0;
    struct Patient p;

    printf("\nEnter Patient ID to search: ");
    scanf("%d", &searchId);

    while (fread(&p, sizeof(struct Patient), 1, fp)) {
        if (p.id == searchId) {
            printf("\n--- Patient Found ---\n");
            printf("ID      : %d\n", p.id);
            printf("Name    : %s\n", p.name);
            printf("Age     : %d\n", p.age);
            printf("Gender  : %s\n", p.gender);
            printf("Disease : %s\n", p.disease);
            printf("Doctor  : %s\n", p.doctor);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\n[Info] No patient found with ID %d.\n", searchId);
    }
    fclose(fp);
}

void deletePatient() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    int delId, found = 0;
    struct Patient p;

    printf("\nEnter Patient ID to discharge/delete: ");
    scanf("%d", &delId);

    while (fread(&p, sizeof(struct Patient), 1, fp)) {
        if (p.id == delId) {
            found = 1;
        } else {
            fwrite(&p, sizeof(struct Patient), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found) {
        printf("\n[Success] Patient ID %d discharged and record deleted.\n", delId);
    } else {
        printf("\n[Info] Patient ID %d not found.\n", delId);
    }
}
