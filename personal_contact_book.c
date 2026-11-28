#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define FILE_NAME "contacts.txt"
#define TEMP_FILE "temp.txt"

struct Contact {
    char name[50];
    char phone[20];
    char email[60];
};

/* Function Prototypes */
void addContact();
void displayContacts();
void searchContact();
void updateContact();
void deleteContact();
void clearInputBuffer();
void readLine(char *text, int size);
void toLowerStr(const char *src, char *dest);
void removeNewline(char *text);
int readContact(FILE *fp, struct Contact *c);

int main() {
    int choice;

    while (1) {
        printf("\n========================================\n");
        printf("         PERSONAL CONTACT BOOK\n");
        printf("========================================\n");
        printf("1. Add New Contact\n");
        printf("2. Display All Contacts\n");
        printf("3. Search Contact by Name\n");
        printf("4. Update Contact Details\n");
        printf("5. Delete Contact\n");
        printf("6. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: addContact(); break;
            case 2: displayContacts(); break;
            case 3: searchContact(); break;
            case 4: updateContact(); break;
            case 5: deleteContact(); break;
            case 6:
                printf("Exiting Personal Contact Book. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Select between 1 and 6.\n");
        }
    }

    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void readLine(char *text, int size) {
    size_t length;

    if (fgets(text, size, stdin) != NULL) {
        length = strlen(text);
        if (length > 0 && text[length - 1] == '\n') {
            text[length - 1] = '\0';
        } else {
            clearInputBuffer();
        }
    }
}

void toLowerStr(const char *src, char *dest) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

void removeNewline(char *text) {
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] == '\n') {
            text[i] = '\0';
            break;
        }
        i++;
    }
}

/* Each contact is stored in three consecutive text lines. */
int readContact(FILE *fp, struct Contact *c) {
    if (fgets(c->name, sizeof(c->name), fp) == NULL) {
        return 0;
    }
    if (fgets(c->phone, sizeof(c->phone), fp) == NULL) {
        return 0;
    }
    if (fgets(c->email, sizeof(c->email), fp) == NULL) {
        return 0;
    }

    removeNewline(c->name);
    removeNewline(c->phone);
    removeNewline(c->email);
    return 1;
}

void addContact() {
    FILE *fp = fopen(FILE_NAME, "a");
    struct Contact c;

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Full Name    : ");
    readLine(c.name, sizeof(c.name));
    printf("Enter Phone Number : ");
    readLine(c.phone, sizeof(c.phone));
    printf("Enter Email Address: ");
    readLine(c.email, sizeof(c.email));

    fprintf(fp, "%s\n%s\n%s\n", c.name, c.phone, c.email);
    fclose(fp);

    printf("Contact saved successfully!\n");
}

void displayContacts() {
    FILE *fp = fopen(FILE_NAME, "r");
    struct Contact c;
    int count = 0;

    if (fp == NULL) {
        printf("\nNo contacts found. File does not exist yet.\n");
        return;
    }

    printf("\n%-25s %-18s %-30s\n", "Name", "Phone Number", "Email Address");
    printf("---------------------------------------------------------------------------\n");

    while (readContact(fp, &c)) {
        printf("%-25s %-18s %-30s\n", c.name, c.phone, c.email);
        count++;
    }

    if (count == 0) {
        printf("Contact book is empty.\n");
    } else {
        printf("---------------------------------------------------------------------------\n");
        printf("Total Contacts: %d\n", count);
    }

    fclose(fp);
}

void searchContact() {
    FILE *fp = fopen(FILE_NAME, "r");
    char query[50], queryLower[50], nameLower[50];
    int found = 0;
    struct Contact c;

    if (fp == NULL) {
        printf("\nNo contacts found.\n");
        return;
    }

    printf("\nEnter Name to search: ");
    readLine(query, sizeof(query));
    toLowerStr(query, queryLower);

    while (readContact(fp, &c)) {
        toLowerStr(c.name, nameLower);
        if (strstr(nameLower, queryLower) != NULL) {
            printf("\n--- Contact Found ---\n");
            printf("Name  : %s\n", c.name);
            printf("Phone : %s\n", c.phone);
            printf("Email : %s\n", c.email);
            found = 1;
        }
    }

    if (!found) {
        printf("No contact matching \"%s\" was found.\n", query);
    }

    fclose(fp);
}

void updateContact() {
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp;
    char target[50], targetLower[50], nameLower[50];
    int found = 0;
    struct Contact c;

    if (fp == NULL) {
        printf("\nNo contacts found.\n");
        return;
    }

    temp = fopen(TEMP_FILE, "w");
    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    printf("\nEnter exact Name of contact to update: ");
    readLine(target, sizeof(target));
    toLowerStr(target, targetLower);

    while (readContact(fp, &c)) {
        toLowerStr(c.name, nameLower);

        if (strcmp(nameLower, targetLower) == 0 && !found) {
            printf("Enter New Name         : ");
            readLine(c.name, sizeof(c.name));
            printf("Enter New Phone Number : ");
            readLine(c.phone, sizeof(c.phone));
            printf("Enter New Email Address: ");
            readLine(c.email, sizeof(c.email));
            found = 1;
        }

        fprintf(temp, "%s\n%s\n%s\n", c.name, c.phone, c.email);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove(FILE_NAME);
        rename(TEMP_FILE, FILE_NAME);
        printf("Contact updated successfully!\n");
    } else {
        remove(TEMP_FILE);
        printf("Contact \"%s\" not found.\n", target);
    }
}

void deleteContact() {
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp;
    char target[50], targetLower[50], nameLower[50];
    int found = 0;
    struct Contact c;

    if (fp == NULL) {
        printf("\nNo contacts found.\n");
        return;
    }

    temp = fopen(TEMP_FILE, "w");
    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    printf("\nEnter exact Name of contact to delete: ");
    readLine(target, sizeof(target));
    toLowerStr(target, targetLower);

    while (readContact(fp, &c)) {
        toLowerStr(c.name, nameLower);

        if (strcmp(nameLower, targetLower) == 0 && !found) {
            found = 1;
        } else {
            fprintf(temp, "%s\n%s\n%s\n", c.name, c.phone, c.email);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove(FILE_NAME);
        rename(TEMP_FILE, FILE_NAME);
        printf("Contact deleted successfully!\n");
    } else {
        remove(TEMP_FILE);
        printf("Contact \"%s\" not found.\n", target);
    }
}
