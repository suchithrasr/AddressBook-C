/*
 * contact.c
 * ---------------------------------------
 * Address Book Management System
 *
 * Features:
 * 1. Create Contact
 * 2. Search Contact
 * 3. Edit Contact
 * 4. Delete Contact
 * 5. List Contacts
 * 6. Save Contacts to File
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"

/*
 * Validate contact name.
 * Rules:
 * - Name should not be empty.
 * - Only alphabets and spaces are allowed.
 */
int isValidName(char *name)
{
    if (strlen(name) == 0)
        return 0;
    for (int i = 0; name[i] != '\0'; i++)
    {
        if (!isalpha(name[i]) && name[i] != ' ')
            return 0;
    }
    return 1;
}

/*
 * Validate phone number.
 * Rules:
 * - Exactly 10 digits.
 * - Digits only.
 * - Must be unique in address book.
 */
int isValidPhone(char *phone, AddressBook *addressBook)
{
    if (strlen(phone) != 10)
        return 0;
    for (int i = 0; i < 10; i++)
    {
        if (!isdigit(phone[i]))
            return 0;
    }
    /* Check for duplicate phone number */
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            return 0;
    }
    return 1;
}

/*
 * Validate email address.
 * Rules:
 * - Must contain '@' and '.'
 * - '@' should appear before '.'
 * - Username and domain should exist
 * - No uppercase characters
 * - Must be unique
 */
int isValidEmail(char *email, AddressBook *addressBook)
{
    /* Check duplicate email */
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            return 0; // duplicate
        }
    }

    char *p1 = strchr(email, '@');
    char *p2 = strchr(email, '.');

    if (p1 == NULL || p2 == NULL)
        return 0;
    if (p1 > p2)
        return 0;
    if (p1 == email)
        return 0;
    if (*(p1 + 1) == '\0')
        return 0;
    if (*(p2 + 1) == '\0')
        return 0;

    /* Reject uppercase characters */
    for (int i = 0; email[i] != '\0'; i++)
    {
        if (isupper(email[i]))
        {
            return 0; // uppercase found → invalid
        }
    }

    return 1; // valid (no uppercase, passes @/.)
}

/*
 * Initialize address book.
 * Loads all saved contacts from file.
 */
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0; // initializes the contact count with 0
    loadContactsFromFile(addressBook);
}

/*
 * Create a new contact.
 * Validates user input before storing it.
 */
void createContact(AddressBook *addressBook)
{
    char name[50];
    char phone[20];
    char email[50];

    /* Read and validate name */
    do
    {
        printf("Enter Name: ");
        getchar();
        scanf("%[^\n]", name);
        if (!isValidName(name))
            printf("Invalid name. Use letters and spaces only.\n");
    } while (!isValidName(name));

    /* Read and validate phone number */
    do
    {
        printf("Enter Phone (10 digits): ");
        scanf("%s", phone);
        if (!isValidPhone(phone, addressBook))
            printf("Invalid or duplicate phone number.\n");
    } while (!isValidPhone(phone, addressBook));

    /* Read and validate email */
    do
    {
        printf("Enter Email: ");
        scanf("%s", email);
        if (!isValidEmail(email, addressBook))
            printf("Invalid or duplicate email.\n");
    } while (!isValidEmail(email, addressBook));

    /* Store contact details */
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);

    addressBook->contactCount++;

    /* Save updated contact list */
    saveContactsToFile(addressBook);
    printf("Contact has been Successfully created\n");
}

/*
 * Search contact by:
 * 1. Name
 * 2. Phone
 * 3. Email
 *
 * Returns:
 * 1 -> Found
 * 0 -> Not found
 */
int searchContact(AddressBook *addressBook)
{
    int choice;
    char search[50];
    int found = 0;

    /* Display available search options */

    printf("\nSearch by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice:");
    scanf("%d", &choice);
    printf("Enter search: ");
    getchar();
    scanf("%[^\n]", search);

    /* Traverse all contacts and compare */
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        int match = 0;
        /* Perform search based on user choice */
        switch (choice)
        {
        case 1:
            if (strcasecmp(addressBook->contacts[i].name, search) == 0)
                match = 1;
            break;
        case 2:
            if (strcmp(addressBook->contacts[i].phone, search) == 0)
                match = 1;
            break;
        case 3:
            if (strcasecmp(addressBook->contacts[i].email, search) == 0)
                match = 1;
            break;

        default:
            printf("Invalid search choice.\n");
            return 0;
        }
        if (match)
        {
            /* Display matching contact details */
            printf("%d. %s\t%s\t%s\n", i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            found = 1;
        }
    }

    if (!found) // found==0
    {
        printf("\nContact not found.\n");
        return 0;
    }
    else
        printf("\nContact found.\n");

    return 1;
}

/*
 * Edit an existing contact.
 * User can modify Name, Phone or Email.
 */
void editContact(AddressBook *addressBook)
{
    if (!searchContact(addressBook))
    {
        printf("Can't edit. Contact not available.\n");
        return;
    }

    /* Continue only if contact exists */

    int index;
    printf("Enter the index of contact you want to edit: ");
    scanf("%d", &index);
    if (index < 1 || index > addressBook->contactCount)
    {
        printf("Invalid index!\n");
        return;
    }
    index--;

    /* Display editable fields */
    int choice;
    printf("\nEdit Contact:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    char name[50];
    char phone[20];
    char email[50];
    switch (choice)
    {
    /* Update contact name */
    case 1:
        do
        {
            printf("Enter new Name: ");
            getchar();
            scanf("%[^\n]", name);
            if (!isValidName(name))
                printf("Invalid name.\n");
        } while (!isValidName(name));
        strcpy(addressBook->contacts[index].name, name);
        break;
        /* Update contact phone number */
    case 2:
        do
        {
            printf("Enter new Phone: ");
            scanf("%s", phone);
            if (!isValidPhone(phone, addressBook))
                printf("Invalid/duplicate phone.\n");
        } while (!isValidPhone(phone, addressBook));
        strcpy(addressBook->contacts[index].phone, phone);
        break;
        /* Update contact email address */
    case 3:
        do
        {
            printf("Enter new Email: ");
            scanf("%s", email);
            if (!isValidEmail(email, addressBook))
                printf("Invalid/duplicate email.\n");
        } while (!isValidEmail(email, addressBook));
        strcpy(addressBook->contacts[index].email, email);
        break;

    default:
        printf("Invalid choice.\n");
        return;
    }
    /* Save modified contact details */
    saveContactsToFile(addressBook);
    printf("Contact updated successfully.\n");
}

/*
 * Delete a contact.
 * Remaining contacts are shifted left
 * to fill the removed record position.
 */
void deleteContact(AddressBook *addressBook)
{
    if (!searchContact(addressBook))
    {
        printf("Can't delete. Contact not available.\n");
        return;
    }

    int index;
    printf("Enter the index of contact you want to delete: ");
    scanf("%d", &index);
    if (index < 1 || index > addressBook->contactCount)
    {
        printf("Invalid index!\n");
        return;
    }
    index--;

    /* Shift contacts to overwrite deleted record */
    for (int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    /* Reduce total contact count */
    addressBook->contactCount--;
    /* Save changes to file */
    saveContactsToFile(addressBook);
    printf("Contact deleted successfully.\n");
}

/*
 * Display contacts.
 * Sorting options:
 * 1. Name
 * 2. Phone
 * 3. Email
 *
 * Bubble sort is used for ordering.
 */
void listContacts(AddressBook *addressBook, int sortCriteria)
{
    Contact temp;
    switch (sortCriteria)
    {
    /* Sort contacts alphabetically by name */
    case 1:
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                if (strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0)
                {
                    temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }
        }
        break;
        /* Sort contacts based on phone number */
    case 2:
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                if (strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0)
                {
                    temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }
        }
        break;
        /* Sort contacts alphabetically by email */
    case 3:
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                if (strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0)
                {
                    /* Swap adjacent contacts */
                    temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }
        }
        break;
    default:
        break;
    }
    /* Display sorted contact list */
    printf("\nTotal contacts: %d\n", addressBook->contactCount);
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%d.%s\t%s\t%s\n", i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}

/*
 * Save contacts and terminate program.
 */
void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}
