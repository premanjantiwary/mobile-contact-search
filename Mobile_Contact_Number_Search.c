#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 50
#define NAME_LENGTH 50
#define NUMBER_LENGTH 16

typedef struct {
    char name[NAME_LENGTH];
    char number[NUMBER_LENGTH];
} Contact;

Contact contacts[MAX_CONTACTS];
int contactCount = 0;

/* Read a full line from stdin and discard any overflow past size - 1. */
static int readLine(char buf[], int size) {
    if (fgets(buf, size, stdin) == NULL) {
        return 0;
    }

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    return 1;
}

static int readInt(int *out) {
    char line[32];
    char *end;
    long val;

    if (!readLine(line, sizeof(line))) {
        return 0;
    }
    if (line[0] == '\0') {
        return 0;
    }

    val = strtol(line, &end, 10);
    while (*end == ' ' || *end == '\t') {
        end++;
    }
    if (*end != '\0') {
        return 0;
    }

    *out = (int)val;
    return 1;
}

static int isBlank(const char text[]) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (!isspace((unsigned char)text[i])) {
            return 0;
        }
    }
    return 1;
}

/* Accept 7 to 15 digits; stored as text to preserve leading zeroes. */
int isValidNumber(const char number[]) {
    size_t len = strlen(number);

    if (len < 7 || len > 15) {
        return 0;
    }

    for (size_t i = 0; i < len; i++) {
        if (!isdigit((unsigned char)number[i])) {
            return 0;
        }
    }

    return 1;
}

/* Linear search: returns index if found, -1 otherwise. */
int searchContact(const char number[]) {
    for (int i = 0; i < contactCount; i++) {
        if (strcmp(contacts[i].number, number) == 0) {
            return i;
        }
    }
    return -1;
}

void addContact(void) {
    Contact newContact;
    char numberInput[64];

    if (contactCount == MAX_CONTACTS) {
        printf("\nContact list is full. Cannot add more contacts.\n");
        return;
    }

    printf("\nEnter contact name: ");
    if (!readLine(newContact.name, sizeof(newContact.name)) || isBlank(newContact.name)) {
        printf("Name cannot be empty.\n");
        return;
    }

    printf("Enter mobile number (7 to 15 digits): ");
    if (!readLine(numberInput, sizeof(numberInput))) {
        printf("Invalid input.\n");
        return;
    }

    if (!isValidNumber(numberInput)) {
        printf("Invalid mobile number. Use 7 to 15 digits only.\n");
        return;
    }

    if (searchContact(numberInput) != -1) {
        printf("This mobile number already exists in the contact list.\n");
        return;
    }

    strcpy(newContact.number, numberInput);
    contacts[contactCount] = newContact;
    contactCount++;

    printf("Contact added successfully.\n");
}

void displayContacts(void) {
    if (contactCount == 0) {
        printf("\nNo contacts are stored yet.\n");
        return;
    }

    printf("\n--------------- CONTACT LIST ---------------\n");
    printf("%-6s %-25s %-16s\n", "No.", "Name", "Mobile Number");
    printf("---------------------------------------------\n");

    for (int i = 0; i < contactCount; i++) {
        printf("%-6d %-25s %-16s\n",
               i + 1, contacts[i].name, contacts[i].number);
    }

    printf("---------------------------------------------\n");
}

void deleteContact(void) {
    int position;

    if (contactCount == 0) {
        printf("\nContact list is empty. Nothing to delete.\n");
        return;
    }

    displayContacts();

    printf("\nEnter the contact position to delete: ");
    if (!readInt(&position)) {
        printf("Invalid input. Please enter a number.\n");
        return;
    }

    if (position < 1 || position > contactCount) {
        printf("Invalid position. Choose a number from 1 to %d.\n", contactCount);
        return;
    }

    for (int i = position - 1; i < contactCount - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    contactCount--;
    printf("Contact deleted successfully.\n");
}

void findContact(void) {
    char numberInput[64];

    if (contactCount == 0) {
        printf("\nContact list is empty. Nothing to search.\n");
        return;
    }

    printf("\nEnter mobile number to search: ");
    if (!readLine(numberInput, sizeof(numberInput))) {
        printf("Invalid input.\n");
        return;
    }

    if (!isValidNumber(numberInput)) {
        printf("Invalid mobile number format.\n");
        return;
    }

    int index = searchContact(numberInput);
    if (index == -1) {
        printf("Contact number not found.\n");
    } else {
        printf("\nContact found!\n");
        printf("Name         : %s\n", contacts[index].name);
        printf("Mobile Number: %s\n", contacts[index].number);
        printf("Position     : %d\n", index + 1);
    }
}

int main(void) {
    int choice = 0;

    do {
        printf("\n========== MOBILE CONTACT MANAGER ==========\n");
        printf("1. Add Contact\n");
        printf("2. Delete Contact by Position\n");
        printf("3. Display All Contacts\n");
        printf("4. Search Mobile Number\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (!readInt(&choice)) {
            printf("Invalid input. Please enter a number from 1 to 5.\n");
            continue;
        }

        switch (choice) {
            case 1:
                addContact();
                break;
            case 2:
                deleteContact();
                break;
            case 3:
                displayContacts();
                break;
            case 4:
                findContact();
                break;
            case 5:
                printf("\nExiting Mobile Contact Manager. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please select 1 to 5.\n");
        }
    } while (choice != 5);

    return 0;
}
