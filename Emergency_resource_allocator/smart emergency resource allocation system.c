#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Emergency {
    int request_id;
    char person_name[50];
    char emergency_type[50];
    int priority;
    struct Emergency *next;
};

struct Resource {
    int resource_id;
    char resource_name[50];
    int available;
    struct Resource *next;
};

struct Report {
    int request_id;
    char person_name[50];
    char emergency_type[50];
    int priority;
    char resource_name[50];
    struct Report *next;
};

struct Emergency *emHead = NULL;
struct Resource *resHead = NULL;
struct Report *repHead = NULL;

void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

const char *getPriorityText(int priority) {
    switch (priority) {
        case 1: return "CRITICAL";
        case 2: return "HIGH";
        case 3: return "MEDIUM";
        case 4: return "LOW";
        default: return "UNKNOWN";
    }
}

void registerEmergency(void) {
    struct Emergency *newNode;
    struct Emergency *temp;

    newNode = (struct Emergency *)malloc(sizeof(struct Emergency));
    if (newNode == NULL) {
        printf("\nMemory allocation failed!\n");
        return;
    }

    printf("\nEnter Request ID: ");
    while (scanf("%d", &newNode->request_id) != 1) {
        clearInput();
        printf("Invalid ID. Enter a number: ");
    }
    clearInput();

    printf("Enter Person Name: ");
    scanf(" %49[^\n]", newNode->person_name);
    clearInput();

    printf("Enter Emergency Type: ");
    scanf(" %49[^\n]", newNode->emergency_type);
    clearInput();

    printf("\nSelect Priority:\n");
    printf("1. Critical\n");
    printf("2. High\n");
    printf("3. Medium\n");
    printf("4. Low\n");

    do {
        printf("Enter Priority: ");
        if (scanf("%d", &newNode->priority) != 1) {
            newNode->priority = 0;
        }
        clearInput();
        if (newNode->priority < 1 || newNode->priority > 4) {
            printf("Please enter a priority from 1 to 4.\n");
        }
    } while (newNode->priority < 1 || newNode->priority > 4);

    newNode->next = NULL;

    if (emHead == NULL || newNode->priority < emHead->priority) {
        newNode->next = emHead;
        emHead = newNode;
    } else {
        temp = emHead;
        while (temp->next != NULL && temp->next->priority <= newNode->priority) {
            temp = temp->next;
        }
        newNode->next = temp->next;
        temp->next = newNode;
    }

    printf("\nEmergency Registered Successfully!\n");
}

void displayPendingEmergencies(void) {
    struct Emergency *temp;

    if (emHead == NULL) {
        printf("\nNo pending emergencies.\n");
        return;
    }

    printf("\n%-10s %-18s %-20s %-10s\n", "Req ID", "Person Name", "Emergency Type", "Priority");
    printf("------------------------------------------------------------\n");
    for (temp = emHead; temp != NULL; temp = temp->next) {
        printf("%-10d %-18s %-20s %-10s\n",
               temp->request_id,
               temp->person_name,
               temp->emergency_type,
               getPriorityText(temp->priority));
    }
}

void registerResource(void) {
    struct Resource *newRes;
    struct Resource *temp;

    newRes = (struct Resource *)malloc(sizeof(struct Resource));
    if (newRes == NULL) {
        printf("\nMemory allocation failed!\n");
        return;
    }

    printf("\nResource ID: ");
    while (scanf("%d", &newRes->resource_id) != 1) {
        clearInput();
        printf("Invalid ID. Enter a number: ");
    }
    clearInput();

    printf("Resource Name: ");
    scanf(" %49[^\n]", newRes->resource_name);
    clearInput();

    printf("Availability: ");
    while (scanf("%d", &newRes->available) != 1 || newRes->available < 0) {
        clearInput();
        printf("Invalid value. Enter 0 or a positive number: ");
    }
    clearInput();

    newRes->next = NULL;

    if (resHead == NULL) {
        resHead = newRes;
    } else {
        temp = resHead;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newRes;
    }

    printf("\nResource Registered Successfully!\n");
}

void displayAvailableResources(void) {
    struct Resource *temp;
    int found = 0;

    if (resHead == NULL) {
        printf("\nNo resources registered yet.\n");
        return;
    }

    printf("\n%-12s %-25s %-12s\n", "Resource ID", "Resource Name", "Available");
    printf("---------------------------------------------------\n");
    for (temp = resHead; temp != NULL; temp = temp->next) {
        if (temp->available > 0) {
            printf("%-12d %-25s %-12d\n",
                   temp->resource_id,
                   temp->resource_name,
                   temp->available);
            found = 1;
        }
    }

    if (!found) {
        printf("No available resources right now.\n");
    }
}

struct Resource *linearSearchResource(void) {
    struct Resource *temp;
    for (temp = resHead; temp != NULL; temp = temp->next) {
        if (temp->available > 0) {
            return temp;
        }
    }
    return NULL;
}

void addToReport(const struct Emergency *em, const char *resourceName) {
    struct Report *newRep;
    struct Report *temp;

    newRep = (struct Report *)malloc(sizeof(struct Report));
    if (newRep == NULL) {
        return;
    }

    newRep->request_id = em->request_id;
    strcpy(newRep->person_name, em->person_name);
    strcpy(newRep->emergency_type, em->emergency_type);
    newRep->priority = em->priority;
    strcpy(newRep->resource_name, resourceName);
    newRep->next = NULL;

    if (repHead == NULL) {
        repHead = newRep;
    } else {
        temp = repHead;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newRep;
    }
}

void processNextEmergency(void) {
    struct Resource *res;
    struct Emergency *current;

    if (emHead == NULL) {
        printf("\nNo pending emergencies to process.\n");
        return;
    }

    res = linearSearchResource();
    if (res == NULL) {
        printf("\nNo available resources to allocate!\n");
        return;
    }

    current = emHead;
    emHead = emHead->next;
    res->available--;

    printf("\n============================================\n");
    printf("            EMERGENCY PROCESSING            \n");
    printf("============================================\n\n");
    printf("Request ID: %d\n", current->request_id);
    printf("Person: %s\n", current->person_name);
    printf("Emergency: %s\n", current->emergency_type);
    printf("Priority: %s\n\n", getPriorityText(current->priority));
    printf("Allocated Resource: %s\n\n", res->resource_name);
    printf("Emergency Processed Successfully!\n");
    printf("============================================\n");

    addToReport(current, res->resource_name);
    free(current);
}

void displayEmergencyReport(void) {
    struct Report *temp;

    if (repHead == NULL) {
        printf("\nNo processed emergencies yet.\n");
        return;
    }

    printf("\n%-8s %-15s %-18s %-10s %-18s\n",
           "Req ID", "Person", "Emergency", "Priority", "Allocated Resource");
    printf("------------------------------------------------------------------------\n");
    for (temp = repHead; temp != NULL; temp = temp->next) {
        printf("%-8d %-15s %-18s %-10s %-18s\n",
               temp->request_id,
               temp->person_name,
               temp->emergency_type,
               getPriorityText(temp->priority),
               temp->resource_name);
    }
}

void freeAllMemory(void) {
    struct Emergency *eTemp;
    struct Resource *rTemp;
    struct Report *pTemp;

    while (emHead != NULL) {
        eTemp = emHead;
        emHead = emHead->next;
        free(eTemp);
    }
    while (resHead != NULL) {
        rTemp = resHead;
        resHead = resHead->next;
        free(rTemp);
    }
    while (repHead != NULL) {
        pTemp = repHead;
        repHead = repHead->next;
        free(pTemp);
    }
}

int main(void) {
    int choice;

    while (1) {
        printf("\n============================================\n");
        printf("        EMERGENCY RESOURCE ALLOCATION       \n");
        printf("============================================\n\n");
        printf("1. Register Emergency\n");
        printf("2. Display Pending Emergencies\n");
        printf("3. Register Resources\n");
        printf("4. Display Available Resources\n");
        printf("5. Process Next Emergency\n");
        printf("6. Display Emergency Report\n");
        printf("7. Exit\n\n");
        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("\nInvalid input. Please enter a number from 1 to 7.\n");
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                registerEmergency();
                break;
            case 2:
                displayPendingEmergencies();
                break;
            case 3:
                registerResource();
                break;
            case 4:
                displayAvailableResources();
                break;
            case 5:
                processNextEmergency();
                break;
            case 6:
                displayEmergencyReport();
                break;
            case 7:
                freeAllMemory();
                printf("\nExiting RESQNET.\n");
                return 0;
            default:
                printf("\nInvalid choice! Please select from 1 to 7.\n");
        }
    }
}