#include <stdio.h>
#include "file.h"
#include "contact.h"

/*
 * Saves all contacts from address book into a CSV file.
 * File format:
 * First line  -> Total number of contacts
 * Remaining lines -> name,phone,email
 */
void saveContactsToFile(AddressBook *addressBook)
{
    /* Open file in write mode */
    FILE *fptr = fopen("contacts.csv", "w");

    /* Check whether file opened successfully */
    if (fptr == NULL)
    {
        printf("Error: Couldn't open file for writing.\n");
        return;
    }

    /* Store total number of contacts */
    fprintf(fptr, "%d\n", addressBook->contactCount);

    /* Write each contact record into file */
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    /* Close file after writing */
    fclose(fptr);
}

/*
 * Loads contacts from CSV file into address book.
 * Reads contact count first and then loads
 * all stored contact records.
 */
void loadContactsFromFile(AddressBook *addressBook)
{
    /* Open file in read mode */
    FILE *fptr = fopen("contacts.csv", "r");

    /* Handle file not found condition */
    if (fptr == NULL)
    {
        printf("No saved contacts found. Empty address book.\n");
        addressBook->contactCount = 0;
        return;
    }

    /* Read total number of contacts */
    fscanf(fptr, "%d\n", &(addressBook->contactCount));

    /* Read contact details one by one */
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fptr, "%[^,],%[^,],%[^\n]\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    /* Close file after reading */
    fclose(fptr);
}