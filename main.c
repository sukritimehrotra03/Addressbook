/* Name: Sukriti Mehrotra
Date: 25/09/2024
Description: An addressbook that allows the user to perform 
various functions on the contacts. */

#include <stdio.h>
#include "contact.h"

int main() 
{
    int choice;
    AddressBook addressBook; // Create the structure variable
    initialize(&addressBook); // Initialize the address book
    // Function Call to sort the contacts alphabetically
    sort_alphabetically(&addressBook);

    do {
        // Print the address book menu
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        // Take user's choice
        scanf("%d", &choice);
        
        // Call the function according to the choice
        switch (choice) 
		{
            case 1:
                createContact(&addressBook); // Function Call to create a contact
                break;
            case 2:
                searchContact(&addressBook); // Function Call to search a contact
                break;
            case 3:
                editContact(&addressBook); // Function Call to edit a contact
                break;
            case 4:
                deleteContact(&addressBook); // Function Call to delete a contact
                break;
            case 5:
                listContacts(&addressBook); // Function Call to list all the contact
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook); // Function Call to save all the contacts to file
                break;
            default:
                printf("Invalid choice. Please try again.\n"); // For invalid choice
        }
    } while (choice != 6);
    
       return 0;
}
