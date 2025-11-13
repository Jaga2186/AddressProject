#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct entry {
    char name[50], doorno[50], aptmtn[50], strt[50], place[50], city[50], pincode[10], contact[20], email[50];
    struct entry *lptr, *rptr;
};

struct entry *start = NULL, *end = NULL;

// Function declarations
void addentry();
void displayall();
void save();
void display();
void disp_file();
void modify();
void delete();
void deleteall();
int strcasecmp_custom(const char *a, const char *b);

int main() {
    int ch = 0;
    while (ch != 8) {
        system("cls");  // for Windows, use "clear" on Linux/macOS
        printf("\t\t\tADDRESS BOOK PROJECT\n");
        printf("Menu:\n");
        printf("\t(1) Add a new entry\n");
        printf("\t(2) Display all details\n");
        printf("\t(3) Display details of a specific person\n");
        printf("\t(4) Load entries from the file\n");
        printf("\t(5) Modify an entry\n");
        printf("\t(6) Delete an entry\n");
        printf("\t(7) Delete all entries\n");
        printf("\t(8) Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);
        getchar(); // consume newline

        switch(ch) {
            case 1: addentry(); break;
            case 2: displayall(); break;
            case 3: display(); break;
            case 4: disp_file(); break;
            case 5: modify(); break;
            case 6: delete(); break;
            case 7: deleteall(); break;
            case 8: printf("Exiting...\n"); exit(0);
            default: printf("Invalid choice!\n");
        }
        printf("\nPress Enter to continue...");
        getchar();
    }
    return 0;
}

// Case-insensitive string compare
int strcasecmp_custom(const char *a, const char *b) {
    while (*a && *b) {
        char ca = tolower((unsigned char)*a);
        char cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++; b++;
    }
    return *a - *b;
}

// Add entry in sorted order
void addentry() {
    struct entry *newe, *tmp;
    newe = (struct entry *)malloc(sizeof(struct entry));
    if (!newe) { printf("Memory allocation failed!\n"); return; }

    printf("\nEnter the details:\n");

    printf("Name: "); fgets(newe->name, sizeof(newe->name), stdin); strtok(newe->name, "\n");
    printf("Door no: "); fgets(newe->doorno, sizeof(newe->doorno), stdin); strtok(newe->doorno, "\n");
    printf("Apartment: "); fgets(newe->aptmtn, sizeof(newe->aptmtn), stdin); strtok(newe->aptmtn, "\n");
    printf("Street: "); fgets(newe->strt, sizeof(newe->strt), stdin); strtok(newe->strt, "\n");
    printf("Place: "); fgets(newe->place, sizeof(newe->place), stdin); strtok(newe->place, "\n");
    printf("City: "); fgets(newe->city, sizeof(newe->city), stdin); strtok(newe->city, "\n");
    printf("Pincode: "); fgets(newe->pincode, sizeof(newe->pincode), stdin); strtok(newe->pincode, "\n");
    printf("Contact: "); fgets(newe->contact, sizeof(newe->contact), stdin); strtok(newe->contact, "\n");
    printf("Email: "); fgets(newe->email, sizeof(newe->email), stdin); strtok(newe->email, "\n");

    newe->lptr = newe->rptr = NULL;

    if (start == NULL) {
        start = end = newe;
    } else {
        tmp = start;
        while (tmp->rptr != NULL && strcasecmp_custom(tmp->name, newe->name) < 0)
            tmp = tmp->rptr;

        if (strcasecmp_custom(tmp->name, newe->name) > 0) {
            newe->rptr = tmp;
            newe->lptr = tmp->lptr;
            if (tmp->lptr) tmp->lptr->rptr = newe;
            tmp->lptr = newe;
            if (tmp == start) start = newe;
        } else {
            newe->lptr = tmp;
            newe->rptr = tmp->rptr;
            if (tmp->rptr) tmp->rptr->lptr = newe;
            tmp->rptr = newe;
            if (tmp == end) end = newe;
        }
    }
    save();
    printf("Entry added successfully!\n");
}

// Display all entries
void displayall() {
    struct entry *tmp = start;
    int i = 0;
    if (!start) {
        printf("No entries available.\n");
        return;
    }
    while (tmp != NULL) {
        printf("\nEntry %d:\n", ++i);
        printf("Name: %s\nAddress: %s, %s, %s, %s, %s\nPincode: %s\nContact: %s\nEmail: %s\n",
               tmp->name, tmp->doorno, tmp->aptmtn, tmp->strt,
               tmp->place, tmp->city, tmp->pincode, tmp->contact, tmp->email);
        tmp = tmp->rptr;
    }
}

// Save to file
void save() {
    FILE *f = fopen("address_book.txt", "w");
    if (!f) { printf("Error saving file!\n"); return; }
    struct entry *tmp = start;
    while (tmp != NULL) {
        fprintf(f, "%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n",
                tmp->name, tmp->doorno, tmp->aptmtn, tmp->strt,
                tmp->place, tmp->city, tmp->pincode, tmp->contact, tmp->email);
        tmp = tmp->rptr;
    }
    fclose(f);
}

// Display a specific person
void display() {
    char name[50];
    printf("Enter name to search: ");
    fgets(name, sizeof(name), stdin);
    strtok(name, "\n");

    struct entry *tmp = start;
    while (tmp != NULL) {
        if (strcasecmp_custom(tmp->name, name) == 0) {
            printf("\nName: %s\nAddress: %s, %s, %s, %s, %s\nPincode: %s\nContact: %s\nEmail: %s\n",
                   tmp->name, tmp->doorno, tmp->aptmtn, tmp->strt,
                   tmp->place, tmp->city, tmp->pincode, tmp->contact, tmp->email);
            return;
        }
        tmp = tmp->rptr;
    }
    printf("Name not found!\n");
}

// Display from file
void disp_file() {
    FILE *f = fopen("address_book.txt", "r");
    if (!f) { printf("No entries in file!\n"); return; }

    struct entry tmp;
    int i = 0;
    while (fgets(tmp.name, sizeof(tmp.name), f)) {
        tmp.name[strcspn(tmp.name, "\n")] = 0;
        fgets(tmp.doorno, sizeof(tmp.doorno), f); strtok(tmp.doorno, "\n");
        fgets(tmp.aptmtn, sizeof(tmp.aptmtn), f); strtok(tmp.aptmtn, "\n");
        fgets(tmp.strt, sizeof(tmp.strt), f); strtok(tmp.strt, "\n");
        fgets(tmp.place, sizeof(tmp.place), f); strtok(tmp.place, "\n");
        fgets(tmp.city, sizeof(tmp.city), f); strtok(tmp.city, "\n");
        fgets(tmp.pincode, sizeof(tmp.pincode), f); strtok(tmp.pincode, "\n");
        fgets(tmp.contact, sizeof(tmp.contact), f); strtok(tmp.contact, "\n");
        fgets(tmp.email, sizeof(tmp.email), f); strtok(tmp.email, "\n");

        printf("\nEntry %d:\n", ++i);
        printf("Name: %s\nAddress: %s, %s, %s, %s, %s\nPincode: %s\nContact: %s\nEmail: %s\n",
               tmp.name, tmp.doorno, tmp.aptmtn, tmp.strt,
               tmp.place, tmp.city, tmp.pincode, tmp.contact, tmp.email);
    }
    fclose(f);
}

// Modify entry
void modify() {
    char name[50], newval[50];
    printf("Enter the name of the person to modify: ");
    fgets(name, sizeof(name), stdin); strtok(name, "\n");

    struct entry *tmp = start;
    while (tmp != NULL) {
        if (strcasecmp_custom(tmp->name, name) == 0) {
            int choice;
            do {
                printf("\nModify Menu:\n");
                printf("1. Name\n2. Door No\n3. Apartment\n4. Street\n5. Place\n6. City\n7. Pincode\n8. Contact\n9. Email\n0. Exit\n");
                printf("Enter choice: ");
                scanf("%d", &choice);
                getchar();

                if (choice >= 1 && choice <= 9) {
                    printf("Enter new value: ");
                    fgets(newval, sizeof(newval), stdin); strtok(newval, "\n");
                    switch (choice) {
                        case 1: strcpy(tmp->name, newval); break;
                        case 2: strcpy(tmp->doorno, newval); break;
                        case 3: strcpy(tmp->aptmtn, newval); break;
                        case 4: strcpy(tmp->strt, newval); break;
                        case 5: strcpy(tmp->place, newval); break;
                        case 6: strcpy(tmp->city, newval); break;
                        case 7: strcpy(tmp->pincode, newval); break;
                        case 8: strcpy(tmp->contact, newval); break;
                        case 9: strcpy(tmp->email, newval); break;
                    }
                    save();
                    printf("Updated!\n");
                }
            } while (choice != 0);
            return;
        }
        tmp = tmp->rptr;
    }
    printf("Name not found!\n");
}

// Delete one entry
void delete() {
    char name[50];
    printf("Enter name to delete: ");
    fgets(name, sizeof(name), stdin); strtok(name, "\n");

    struct entry *tmp = start;
    while (tmp != NULL) {
        if (strcasecmp_custom(tmp->name, name) == 0) {
            if (tmp->lptr) tmp->lptr->rptr = tmp->rptr; else start = tmp->rptr;
            if (tmp->rptr) tmp->rptr->lptr = tmp->lptr; else end = tmp->lptr;
            free(tmp);
            save();
            printf("Entry deleted!\n");
            return;
        }
        tmp = tmp->rptr;
    }
    printf("Name not found!\n");
}

// Delete all
void deleteall() {
    struct entry *tmp = start, *next;
    while (tmp) {
        next = tmp->rptr;
        free(tmp);
        tmp = next;
    }
    start = end = NULL;
    save();
    printf("All entries deleted!\n");
}
