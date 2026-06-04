#ifndef CONTACT_H
#define CONTACT_H

/* Maximum number of contacts that can be stored */
#define MAX_CONTACTS 100

/* Structure to store individual contact details */
typedef struct
{
    char name[50];     // Contact name
    char phone[20];    // Contact phone number
    char email[50];    // Contact email address
} Contact;

/* Structure to maintain complete address book */
typedef struct
{
    Contact contacts[MAX_CONTACTS]; // Array of contacts
    int contactCount;               // Current number of contacts
} AddressBook;

/* Initializes address book and loads contacts from file */
void initialize(AddressBook *addressBook);

/* Creates a new contact after validating user inputs */
void createContact(AddressBook *addressBook);

/* Searches contact using name, phone number or email
   Returns:
   1 -> Contact found
   0 -> Contact not found
*/
int searchContact(AddressBook *addressBook);

/* Modifies an existing contact */
void editContact(AddressBook *addressBook);

/* Deletes a contact from address book */
void deleteContact(AddressBook *addressBook);

/* Displays all contacts with optional sorting */
void listContacts(AddressBook *addressBook, int sortCriteria);

/* Saves all contacts and exits the application */
void saveAndExit(AddressBook *addressBook);

/* Validation functions */

/* Validates contact name */
int isValidName(char *name);

/* Validates phone number and checks uniqueness */
int isValidPhone(char *phone, AddressBook *addressBook);

/* Validates email address and checks uniqueness */
int isValidEmail(char *email, AddressBook *addressBook);

/* File handling functions */

/* Saves all contacts to persistent storage */
void saveContactsToFile(AddressBook *addressBook);

/* Loads contacts from file into address book */
void loadContactsFromFile(AddressBook *addressBook);

#endif