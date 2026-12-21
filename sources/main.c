#include <stdio.h>
#include "contact.h"
#include "file.h"
#include "additional.h"
#include "string_labels.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        choice = get_choice();

        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:
                int sortChoice;
                do {
                    printf("Select sort criteria:\n");
                    printf("1. Sort by name\n");
                    printf("2. Sort by email\n");
                    printf("3. Sort by phone\n");
                    sortChoice = get_choice();
                    if (sortChoice<1 || sortChoice>3) {
                        showMessage(INVALID_OPTION);
                    }
                }while (sortChoice<1 || sortChoice>3);

                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                showFileErrorMessage(saveContactsToFile(&addressBook),1);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

       return 0;
}
