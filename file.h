#ifndef FILE_H
#define FILE_H

#include "contact.h"

//Function declaration to save the contacts into the file
void saveContactsToFile(AddressBook *addressBook);
//Function declaration to save the contacts into the structure from file while initializing
void loadContactsFromFile(AddressBook *addressBook);

#endif
