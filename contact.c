#define _GNU_SOURCE // To use the strcasestr() function
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

// int validate_name(char *name)
// {
//     int i = 0;
//     while(name[i] != '/0')
//     {
//         if(!(isaplpha(name[i])))
//         {
//             return 1;
//         }
//         i++;
//     }
//     return 0;
// }

// Function to compare if the mobile number already exists
int mob_compare(char mob[], AddressBook *addressBook)
{
    for (int i = 0; i < (addressBook->contactCount); i++) // Loop for checking contacts
    {
        if (!(strcmp(mob, (addressBook->contacts[i].phone)))) // Compare phone numbers
        {
            return 1; // Mobile number exists
        }
    }
    return 0; // Mobile number doesn't exist
}

// Function to compare if the email already exists
int email_compare(char email[], AddressBook *addressBook)
{
    char *ptr;
    for (int i = 0; i < (addressBook->contactCount); i++)
    {
        ptr = strcasestr((addressBook->contacts[i].email), email);
        if (ptr) // Compare emails
        {
            return 1; // Email exists
        }
    }
    return 0; // Email doesn't exist
}

// Function to validate if email is @gmail.com
int email_validate(char *email, int count)
{
    char temp[50];
    int i = 0;
    int val = count - 10; // Position to extract domain part
    while (email[i] != '\0')
    {
        temp[i] = email[val + i]; // Extract domain part
        i++;
    }
    char str[11] = "@gmail.com"; // Compare with @gmail.com
    if (!(strcmp(temp, str)))
    {
        return 1; // Valid email
    }
    return 0; // Invalid email
}

// Function to validate mobile number
int mob_validate(char *mob)
{
    int i = 0, count = 0;

    while (mob[count++])
        ; // Count the number of digits
    --count;

    if (count != 10) // Check if number is 10 digits
    {
        printf("Error: Enter 10 digits only!!\n");
        return 1;
    }

    // Validate if all characters are digits
    while (mob[i] != '\0')
    {
        if (!((mob[i] >= '0' && mob[i] <= '9')))
        {
            printf("Error: Enter digits only!!\n");
            return 1;
        }
        i++;
    }
}

// Function to print all contacts in the AddressBook
void printAddressBook(AddressBook *addressBook)
{
    printf("\nAddress Book Contacts: \n");
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%d. ", i + 1);
        printf("%s ", addressBook->contacts[i].name);   // Print name
        printf("%s ", addressBook->contacts[i].phone);  // Print phone number
        printf("%s\n", addressBook->contacts[i].email); // Print email
    }
}

// Function to create a new contact
void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contact */

    // STEP1: Read a name from the user
    // STEP2: Validate the name -> Alphabets
    // True -> Goto STEP3, False -> print error, Goto STEP1
    char name[20];
    int flag;
    do
    {

        printf("\nEnter the name : ");
        scanf(" %[^\n]", name);

        // while(validate_name(name) == 1)
        // {
        //     printf("INFO: Name validation not done, Please enter valid name...\n");
        //     printf("\nEnter a name : ");
        //     scanf("%s", name);
        // }

        flag = 0;
        int i = 0;
        while (name[i] != '\0')
        {
            if (!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z') || (name[i] == ' ')))
            {
                printf("INFO: Name validation not done, Please enter valid name...\n");
                flag = 1;
                break;
            }
            i++;
        }
    } while (flag == 1);

    // STEP3: Read a mobile number from the user
    // STEP4: Validate the mobile number -> Digit & 10 Digits & unique
    // True -> Goto STEP5, False -> print error, Goto STEP3
    char mob[11];
    do
    {
        printf("\nEnter a mobile number : ");
        scanf("%s", mob);
        flag = 0;

        flag = mob_validate(mob);

        if (mob_compare(mob, addressBook) != 0)
        {
            printf("Error: This number already exists! Enter another number!!\n");
            flag = 1;
        }
    } while (flag == 1);

    // STEP5: Read email_id from the user
    // STEP6: Validate the email_ID -> @gmail.com & unique
    // True -> Goto STEP7, False -> print error, Goto STEP5

    char email[50];

    do
    {
        printf("\nEnter an Email ID: ");
        scanf("%s", email);
        flag = 0;
        int i = 0, count = 0;

        while (email[count++])
            ;
        --count;

        if (!(email_validate(email, count)))
        {
            printf("\nError: Enter Email ID with '@gmail.com'\n");
            flag = 1;
        }

        if (email_compare(email, addressBook) != 0)
        {
            printf("\nError: This Email ID already exists! Enter another Email ID!!\n");
            flag = 1;
        }

    } while (flag == 1);

    // STEP7: Store into structure[contact_count]
    if (addressBook->contactCount < MAX_CONTACTS)
    {
        int i = addressBook->contactCount++;
        strcpy(addressBook->contacts[i].name, name);
        strcpy(addressBook->contacts[i].phone, mob);
        strcpy(addressBook->contacts[i].email, email);
        printf("Contact Created!!\n");
    }
    else
    {
        printf("\nError: Contacts have reached the maximum count, new contact cannot be created!!\n");
    }
    sort_alphabetically(addressBook);
}

// Function to search for a contact by name
int search_by_name(AddressBook *addressBook)
{
    char name[20];
    char *found;
    int flag = 0;
    printf("Enter the name: ");
    scanf(" %[^\n]", name); // Read name to search

    for (int i = 0; i < (addressBook->contactCount); i++)
    {
        found = strcasestr((addressBook->contacts[i].name), name); // Compare names
        if (found != NULL)
        {
            // Print found contact name
            printf("%d. %s\n", i, found);
            flag = 1;
        }
    }

    if (flag == 1)
    {
        int i;
        // Ask the index of the contact froom user
        printf("Enter the index of the contact you want : ");
        scanf("%d", &i);
        // Print the required contact details
        printf("\nName: %s \n", addressBook->contacts[i].name);
        printf("Mobile No.: %s \n", addressBook->contacts[i].phone);
        printf("Email ID: %s\n", addressBook->contacts[i].email);

        // Return the index of the contact,
        if (i == 0) // If the index is 0 return non zero value greater than maximum contacts
        {
            return 101;
        }
        else
        {
            return i;
        }
    }
    else
    {
        // Contact not found
        return 0;
    }
}

// Function to search for a contact by mobile number
int search_by_mob(AddressBook *addressBook)
{
    char mob[20];
    printf("Enter the Mobile No.: ");
    scanf(" %[^\n]", mob); // Read mobile number to search

    for (int i = 0; i < (addressBook->contactCount); i++)
    {
        if (!(strcmp(mob, (addressBook->contacts[i].phone)))) // Compare mobile numbers
        {
            // Print found contact details
            printf("\nName: %s \n", addressBook->contacts[i].name);
            printf("Mobile No.: %s \n", addressBook->contacts[i].phone);
            printf("Email ID: %s\n", addressBook->contacts[i].email);
            // Return index of found contact
            if (i == 0) // If the index is 0 return non zero value greater than maximum contacts
            {
                return 101;
            }
            else
            {
                return i;
            }
        }
    }
    return 0; // Contact not found
}

// Function to search for a contact by email
int search_by_email(AddressBook *addressBook)
{
    char email[20];
    char *found;
    int flag = 0;
    printf("Enter the Email ID: ");
    scanf(" %[^\n]", email); // Read email to search

    for (int i = 0; i < (addressBook->contactCount); i++)
    {
        found = strcasestr((addressBook->contacts[i].email), email); // Compare names
        if (found != NULL)
        {
            // Print found contact name
            printf("%d. %s\n", i, found);
            flag = 1;
        }
    }

    if (flag == 1)
    {
        int i;
        // Ask the index of the contact from user
        printf("Enter the index of the contact you want : ");
        scanf("%d", &i);
        // Print the required contact details
        printf("\nName: %s \n", addressBook->contacts[i].name);
        printf("Mobile No.: %s \n", addressBook->contacts[i].phone);
        printf("Email ID: %s\n", addressBook->contacts[i].email);

        // Return the index of the contact,
        if (i == 0) // If the index is 0 return non zero value greater than maximum contacts
        {
            return 101;
        }
        else
        {
            return i;
        }
    }
    else
    {
        // Contact not found
        return 0;
    }
}

// Function to search for a contact
int searchContact(AddressBook *addressBook)
{
    /* Define the logic for search */
    // STEP1: Print the menu (based on what)
    // STEP2: Choose from the menu
    int choice, ind;

    do
    {
        printf("\nSearch Contact Menu:\n");
        printf("1. Search by Name\n");
        printf("2. Search by Mobile Number\n");
        printf("3. Search by Email ID\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch (choice)
        {
        // 1 -> Name
        // Read the name
        // Search name is present in the structure or not
        // Yes -> Print the details about that contact, No -> Print error, Goto STEP1
        case 1:
        {
            ind = search_by_name(addressBook);
            if (ind == 101)
            {
                return 0;
            }
            else if (ind)
            {
                return ind;
            }
            else
            {
                printf("\nContact not found!!\n");
                continue;
            }
        }
        // 2 -> Mobile_no
        // Read the mobile no
        // Search number is present in the structure or not
        // Yes -> Print the details about that contact, No -> Print error, Goto STEP1
        case 2:
        {
            ind = search_by_mob(addressBook);
            if (ind == 101)
            {
                return 0;
            }
            else if (ind)
            {
                return ind;
            }
            else
            {
                printf("\nContact not found!!\n");
                continue;
            }
        }
        // 3 -> Email_ID
        // Read the mobile no
        // Search email is present in the structure or not
        // Yes -> Print the details about that contact, No -> Print error, Goto STEP1
        case 3:
        {
            ind = search_by_email(addressBook);
            if (ind == 101)
            {
                return 0;
            }
            else if (ind)
            {
                return ind;
            }
            else
            {
                printf("\nContact not found!!\n");
                continue;
            }
        }
        case 4:
        {
            printf("Saving and Exiting...\n");
            break;
        }
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
}

// Function to edit the name of a contact
void edit_name(AddressBook *addressBook, int index)
{
    char newName[20];
    printf("Enter the name to be edited with: ");
    scanf(" %[^\n]", newName); // Read the new name

    strcpy(addressBook->contacts[index].name, newName); // Replace the old name with the new one
}

// Function to edit the mobile number of a contact
void edit_mob(AddressBook *addressBook, int index)
{
    char mob[11];
    int flag;
    do
    {
        printf("Enter the Mobile No. to be edited with: ");
        scanf(" %[^\n]", mob); // Read the new mobile number
        flag = 0;

        flag = mob_validate(mob); // Validate the mobile number format

        // Check if the mobile number already exists
        if (mob_compare(mob, addressBook) != 0)
        {
            printf("Error: This number already exists! Enter another number!!\n");
            flag = 1;
        }
    } while (flag == 1); // Repeat if the number is invalid or already exists

    // Replace the old mobile number with the new one
    strcpy(addressBook->contacts[index].phone, mob);
}

// Function to edit the email of a contact
void edit_email(AddressBook *addressBook, int index)
{
    int flag;
    char newEmail[20];
    do
    {

        printf("Enter the Email ID to be edited with: ");
        scanf(" %[^\n]", newEmail); // Read the new email

        flag = 0;
        int count = 0;

        while (newEmail[count++])
            ; // Count the number of characters in the email
        --count;

        // Validate that the email ends with '@gmail.com'
        if (!(email_validate(newEmail, count)))
        {
            printf("Error: Enter Email ID with '@gmail.com'\n");
            flag = 1;
        }

        // Check if the email already exists in the address book
        if (email_compare(newEmail, addressBook) != 0)
        {
            printf("Error: This Email ID already exists! Enter another Email ID!!\n");
            flag = 1;
        }

    } while (flag == 1); // Repeat if the email is invalid or already exists

    // Replace the old email with the new one
    strcpy(addressBook->contacts[index].email, newEmail);
}

// Function to edit a contact
void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */

    // Search for the contact to edit
    int index = searchContact(addressBook);
    int choice;

    do
    {
        // Display the edit contact menu
        printf("\nEdit Contact Menu:\n");
        printf("1. Edit Name\n");
        printf("2. Edit Mobile Number\n");
        printf("3. Edit Email ID\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);

        // Switch to handle different edit options
        switch (choice)
        {
        case 1:
        {
            edit_name(addressBook, index); // Edit name
            printf("The contact name has been edited!\n");
            break;
        }

        case 2:
        {
            edit_mob(addressBook, index); // Edit mobile number
            printf("The contact Mobile No. has been edited!\n");
            break;
        }

        case 3:
        {
            edit_email(addressBook, index); // Edit email
            printf("The contact Email ID has been edited!\n");
            break;
        }
        case 4:
        {
            printf("Saving and Exiting...\n"); // Exit the edit menu
            break;
        }
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4); // Loop until user chooses to exit

    // Sort contacts alphabetically after editing
    sort_alphabetically(addressBook);
}

// Function to delete a contact
void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */

    // Search for the contact to delete
    int index = searchContact(addressBook);
    int i;

    // Shift all contacts after the deleted contact backward by one position
    for (i = index; i < (addressBook->contactCount); i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--; // Reduce the contact count by one
    printf("\nContact Deleted!!\n");
}

// Function to list all contacts
void listContacts(AddressBook *addressBook)
{
    // Sort contacts based on the chosen criteria
    printAddressBook(addressBook); // Print the contacts
}

// Function to sort contacts alphabetically by name
void sort_alphabetically(AddressBook *addressBook)
{
    Contact tempContacts;

    // Apply bubble sort to sort the contacts alphabetically
    for (int i = 0; i < (addressBook->contactCount) - 1; i++)
    {
        for (int j = i + 1; j < (addressBook->contactCount); j++)
        {
            // Compare the names
            if (strcasecmp(addressBook->contacts[i].name, addressBook->contacts[j].name) > 0)
            {
                // Swap the contacts if they are out of order
                tempContacts = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = tempContacts;
            }
        }
    }
}