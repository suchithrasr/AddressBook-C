/*
 * main.c
 * ---------------------------------------
 * Address Book Management System
 *
 * Provides a menu-driven interface to:
 * - Create contacts
 * - Search contacts
 * - Edit contacts
 * - Delete contacts
 * - List contacts
 * - Save contacts
 * - Exit application
 */

#include <stdio.h>
#include <stdlib.h>
#include "contact.h"
#include "file.h"

int main()
{
    int choice, sortChoice;

    /* Create address book object */
    AddressBook addressBook;

    /* Initialize address book and load saved contacts */
    initialize(&addressBook);
    loadContactsFromFile(&addressBook);

    printf("Contacts Loaded Successfully. Total: %d\n",
           addressBook.contactCount);

    /* Display menu repeatedly until user exits */
    do
    {
        printf("\n========= Address Book Menu ==========\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("======================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            /* Create a new contact */
            case 1:
                createContact(&addressBook);
                break;

            /* Search an existing contact */
            case 2:
                searchContact(&addressBook);
                break;

            /* Modify contact details */
            case 3:
                editContact(&addressBook);
                break;

            /* Remove a contact */
            case 4:
                deleteContact(&addressBook);
                break;

            /* Display contacts with sorting option */
            case 5:
                printf("\nSort contacts by:\n");
                printf("0. Default\n");
                printf("1. Name\n");
                printf("2. Phone\n");
                printf("3. Email\n");

                printf("Enter your choice: ");
                scanf("%d", &sortChoice);

                listContacts(&addressBook, sortChoice);
                break;

            /* Save contacts to CSV file */
            case 6:
                saveContactsToFile(&addressBook);
                printf("Contacts saved successfully to file.\n");
                break;

            /* Exit application */
            case 7:
                printf("Exited.\n");
                exit(0);

        }
    }while(choice!=7);

    return 0;
}