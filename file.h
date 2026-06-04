/*
 * file.h
 * ------------------------------------
 * Contains function declarations for
 * file handling operations used in the
 * Address Book Management System.
 */

#ifndef FILE_H
#define FILE_H

#include "contact.h"

/*
 * Saves all contacts from the address book
 * into the contacts.csv file.
 */
void saveContactsToFile(AddressBook *addressBook);

/*
 * Loads all contacts from the contacts.csv file
 * into the address book during program startup.
 */
void loadContactsFromFile(AddressBook *addressBook);

#endif