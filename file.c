#include <stdio.h>
#include <stdio_ext.h>
#include "file.h"

// Function Definition to save contacts to the "contact.csv" file from the structure while exiting
void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fp; //Declare file pointer
    int i;
    // Open the file
    fp = fopen("contact.csv", "w");
    // Store the contact count
    fprintf(fp, "%d\n", addressBook->contactCount);
    // Loop to store each contact into the file
    for(i = 0; i < (addressBook->contactCount) && addressBook->contactCount < MAX_CONTACTS; i++)
    {
        fprintf(fp, "%s, ", addressBook->contacts[i].name); // Print name
        fprintf(fp, "%s, ", addressBook->contacts[i].phone); // Print phone number
        fprintf(fp, "%s\n", addressBook->contacts[i].email); // Print email
    }
    // Close the file
    fclose(fp);
}

// Function Definition to store the contacts from the file into the structure while initializing
void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp; // Declare file pointer
    int i;
    // Open the file
    fp = fopen("contact.csv", "r");
    //Collect the contact count into structure
    fscanf(fp, "%d ", &addressBook->contactCount);
    __fpurge(stdin);
    // Loop to collect each contact from the file and store into the structure
    for(i = 0; i < (addressBook->contactCount); i++)
    {
        fscanf(fp,"%[^,], %[^,], %[^\n] ",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        __fpurge(stdin);
    }
    //Close the file
    fclose(fp);
}