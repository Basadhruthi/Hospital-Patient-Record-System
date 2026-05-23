#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Doctor {
    int doctorId;
    char name[30];
    char specialization[30];
};
union MedicalData {
    char diagnosis[50];
    char prescription[50];
};
struct Patient {
    int patientId;
    char name[30];
    int age;
    char gender;
    struct Doctor doc;
    union MedicalData medical;
};
struct Appointment {
    int patientId;
    int day, month, year;
};
void addPatient();
void viewPatients();
void addAppointment();
int validDate(int d, int m, int y);
int main() {
    int choice;
    do {
        printf("\n===== Hospital Patient Record System =====\n");
        printf("1. Add Patient Record\n");
        printf("2. View Patient Records\n");
        printf("3. Add Appointment\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addPatient();
                    break;
            case 2: viewPatients();
                    break;
            case 3: addAppointment();
                    break;
            case 4: printf("Exiting program...\n");
                    break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 4);
    return 0;
}
void addPatient() {
    FILE *fp;
    struct Patient p;
    fp = fopen("patients.dat", "ab");
    if (fp == NULL) {
        printf("File error!\n");
        return;
    }
    printf("\nEnter Patient ID: ");
    scanf("%d", &p.patientId);
    printf("Enter Patient Name: ");
    scanf(" %[^\n]", p.name);
    printf("Enter Age: ");
    scanf("%d", &p.age);
    printf("Enter Gender (M/F): ");
    scanf(" %c", &p.gender);
    printf("\nEnter Doctor ID: ");
    scanf("%d", &p.doc.doctorId);
    printf("Enter Doctor Name: ");
    scanf(" %[^\n]", p.doc.name);
    printf("Enter Specialization: ");
    scanf(" %[^\n]", p.doc.specialization);
    printf("Enter Diagnosis: ");
    scanf(" %[^\n]", p.medical.diagnosis);
    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);
    printf("Patient record added successfully.\n");
}
void viewPatients() {
    FILE *fp;
    struct Patient p;
    fp = fopen("patients.dat", "rb");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    printf("\n--- Patient Records ---\n");
    while (fread(&p, sizeof(p), 1, fp)) {
        printf("\nPatient ID: %d", p.patientId);
        printf("\nName: %s", p.name);
        printf("\nAge: %d", p.age);
        printf("\nGender: %c", p.gender);
        printf("\nDoctor: %s (%s)", p.doc.name, p.doc.specialization);
        printf("\nDiagnosis: %s\n", p.medical.diagnosis);
        printf("---------------------------");
    }
    fclose(fp);
}
void addAppointment() {
    FILE *fp;
    struct Appointment a;
    fp = fopen("appointments.dat", "ab");
    if (fp == NULL) {
        printf("File error!\n");
        return;
    }
    printf("\nEnter Patient ID: ");
    scanf("%d", &a.patientId);
    do {
        printf("Enter Appointment Date (DD MM YYYY): ");
        scanf("%d%d%d", &a.day, &a.month, &a.year);
    } while (!validDate(a.day, a.month, a.year));
    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);
    printf("Appointment scheduled successfully.\n");
}
int validDate(int d, int m, int y) {
    if (y < 2024 || m < 1 || m > 12 || d < 1 || d > 31) {
        printf("Invalid date! Try again.\n");
        return 0;
    }
    return 1;
}
