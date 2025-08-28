#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

//Creating a contact structure
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

//Creating array of contacts structure
typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount; //To know how many contacts are present
} AddressBook;

//Function declaration for creating contacts
void createContact(AddressBook *addressBook);

//Function declaration for searching contacts
int searchContact(AddressBook *addressBook);

//Function declaration for editing contacts
void editContact(AddressBook *addressBook);

//Function declaration for deleting contacts
void deleteContact(AddressBook *addressBook);

//Function declaration for listing all the contacts
void listContacts(AddressBook *addressBook);

//Function declaration for initializing the contacts to the structure
void initialize(AddressBook *addressBook);

//Function declaration to save the contacts into the file
void saveContactsToFile(AddressBook *AddressBook);

//Function declaration to sort the contacts alphabetically
void sort_alphabetically(AddressBook *addressBook);

#endif