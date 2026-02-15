#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---------------------------
// Structures
// ---------------------------

typedef struct MedicalHistory {
    char record[200];
    struct MedicalHistory* next;
} MedicalHistory;

typedef struct Patient {
    int id;
    char name[50];
    int age;
    char gender[10];
    MedicalHistory* history;   // Stack of medical records
    struct Patient* next;
} Patient;

typedef struct Appointment {
    int patientID;
    char date[20];
    struct Appointment* next;
} Appointment;

// ---------------------------
// Global Pointers
// ---------------------------
Patient* patientHead = NULL;
Appointment* appointmentHead = NULL;

// ---------------------------
// Function Prototypes
// ---------------------------
void addPatient();
void viewPatients();
Patient* findPatient(int id);
void removePatient();
void addMedicalRecord(Patient* p);
void viewMedicalHistory(Patient* p);
void scheduleAppointment();
void viewAppointments();

// ---------------------------
// Functions
// ---------------------------

// Add a new patient
void addPatient() {
    Patient* newPatient = (Patient*)malloc(sizeof(Patient));
    printf("Enter Patient ID: ");
    scanf("%d", &newPatient->id);
    getchar();
    printf("Enter Name: ");
    fgets(newPatient->name, 50, stdin);
    newPatient->name[strcspn(newPatient->name, "\n")] = '\0';
    printf("Enter Age: ");
    scanf("%d", &newPatient->age);
    getchar();
    printf("Enter Gender: ");
    fgets(newPatient->gender, 10, stdin);
    newPatient->gender[strcspn(newPatient->gender, "\n")] = '\0';
    newPatient->history = NULL;
    newPatient->next = patientHead;
    patientHead = newPatient;
    printf("Patient added successfully!\n");
}

// View all patients
void viewPatients() {
    if (patientHead == NULL) {
        printf("No patients available.\n");
        return;
    }
    printf("\n--- Patient List ---\n");
    Patient* temp = patientHead;
    while(temp) {
        printf("ID: %d | Name: %s | Age: %d | Gender: %s\n", temp->id, temp->name, temp->age, temp->gender);
        temp = temp->next;
    }
    printf("-------------------\n");
}

// Find patient by ID
Patient* findPatient(int id) {
    Patient* temp = patientHead;
    while(temp) {
        if(temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

// Remove a patient
void removePatient() {
    int id;
    printf("Enter Patient ID to remove: ");
    scanf("%d", &id);

    Patient* temp = patientHead;
    Patient* prev = NULL;

    while(temp) {
        if(temp->id == id) {
            if(prev) prev->next = temp->next;
            else patientHead = temp->next;

            // Free medical history
            while(temp->history) {
                MedicalHistory* h = temp->history;
                temp->history = temp->history->next;
                free(h);
            }
            free(temp);
            printf("Patient removed successfully!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Patient not found.\n");
}

// Add medical record (push onto stack)
void addMedicalRecord(Patient* p) {
    MedicalHistory* newRecord = (MedicalHistory*)malloc(sizeof(MedicalHistory));
    getchar();
    printf("Enter medical record: ");
    fgets(newRecord->record, 200, stdin);
    newRecord->record[strcspn(newRecord->record, "\n")] = '\0';
    newRecord->next = p->history;
    p->history = newRecord;
    printf("Medical record added!\n");
}

// View medical history (pop from stack order)
void viewMedicalHistory(Patient* p) {
    if(!p->history) {
        printf("No medical history available.\n");
        return;
    }
    printf("--- Medical History for %s ---\n", p->name);
    MedicalHistory* temp = p->history;
    int count = 1;
    while(temp) {
        printf("%d. %s\n", count++, temp->record);
        temp = temp->next;
    }
    printf("-------------------------------\n");
}

// Schedule appointment (enqueue)
void scheduleAppointment() {
    int id;
    printf("Enter Patient ID: ");
    scanf("%d", &id);
    Patient* p = findPatient(id);
    if(!p) {
        printf("Patient not found.\n");
        return;
    }

    Appointment* newApp = (Appointment*)malloc(sizeof(Appointment));
    newApp->patientID = id;
    getchar();
    printf("Enter appointment date (DD-MM-YYYY): ");
    fgets(newApp->date, 20, stdin);
    newApp->date[strcspn(newApp->date, "\n")] = '\0';
    newApp->next = NULL;

    if(!appointmentHead) appointmentHead = newApp;
    else {
        Appointment* temp = appointmentHead;
        while(temp->next) temp = temp->next;
        temp->next = newApp;
    }
    printf("Appointment scheduled!\n");
}

// View all appointments
void viewAppointments() {
    if(!appointmentHead) {
        printf("No appointments scheduled.\n");
        return;
    }
    printf("--- Appointments ---\n");
    Appointment* temp = appointmentHead;
    while(temp) {
        Patient* p = findPatient(temp->patientID);
        if(p)
            printf("Patient: %s | ID: %d | Date: %s\n", p->name, p->id, temp->date);
        temp = temp->next;
    }
    printf("-------------------\n");
}

// ---------------------------
// Main Menu
// ---------------------------
int main() {
    int choice;
    while(1) {
        printf("\n===== Hospital Management System =====\n");
        printf("1. Add Patient\n2. View Patients\n3. Remove Patient\n4. Add Medical Record\n5. View Medical History\n6. Schedule Appointment\n7. View Appointments\n8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: removePatient(); break;
            case 4: {
                int id;
                printf("Enter Patient ID: ");
                scanf("%d", &id);
                Patient* p = findPatient(id);
                if(p) addMedicalRecord(p);
                else printf("Patient not found.\n");
                break;
            }
            case 5: {
                int id;
                printf("Enter Patient ID: ");
                scanf("%d", &id);
                Patient* p = findPatient(id);
                if(p) viewMedicalHistory(p);
                else printf("Patient not found.\n");
                break;
            }
            case 6: scheduleAppointment(); break;
            case 7: viewAppointments(); break;
            case 8: printf("Exiting... Bye!\n"); exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
