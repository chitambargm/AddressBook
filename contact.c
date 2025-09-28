/*Name-Chitambar.G.M 
  Project-1 - AddressBook     
  Date - 04/07/2025
  Student ID - 25008_020*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"


void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook); 
void listContacts(AddressBook *addressBook); 
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void initialize(AddressBook *addressBook); 
void saveAndExit(AddressBook *addressBook);

int validate_number(char number[11], AddressBook *addressBook);
int validate_email(char email[50], AddressBook *addressBook);
int editsearchname(char *name, AddressBook *addressBook);
int editsearchnumber(const char *number, AddressBook *addressBook);
int editsearchemail(const char *email, AddressBook *addressBook);
int deleteSearchName(char name[50], AddressBook *addressBook);
int deleteSearchNumber(char number[11], AddressBook *addressBook);
int deleteSearchEmail(char email[50], AddressBook *addressBook);






void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;

    //populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);

}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

// Function to validate if the phone number is exactly 10 digits, only digits,
// and not already in the address book.
int validate_number(char number[11], AddressBook *addressBook)
{
    int i;
    if(strlen(number)==10) // Check length is exactly 10
    {
        for(i = 0;number[i]!='\0';i++) // Check each character
        {
            if(number[i] >= '0' && number[i]<='9') // Must be a digit
            {
                continue;
            }
            else
            {
                printf("Invalid number.");
                return 1; // if above cases are not satisfied then it will print invalid number
            }
        }

        // Check for duplicate number in address book
        for (i = 0; i < addressBook->contactCount; i++) 
        {
            if (strcmp(addressBook->contacts[i].number, number) == 0)
            {
                printf("Number already exists in Contact list.\n");
                return 1;
            }
        }
        return 0;
    }
    else
    {
        printf("Enter 10 digit number\n");
        return 1; // if we found any duplicate numbers or except digits or more than 10 numbers it prints invalid and asks user to enter 10 digit numbers
    }
}

// Function to validate email address
int validate_email(char email[50], AddressBook *addressBook)
{
    int i, flag = 0 ,to_count = 0;
    

    // Validate characters and presence of @
    for(i = 0;email[i]!='\0';i++)
    {
        if(islower(email[i])) //  lowercase required
        {
            flag = 1;
        }
        else if((isdigit(email[i])) || (email[i] == '.'))
        {
            continue;
        }
        else if(email[i] == '@')
        {
            to_count++;
            if (to_count > 1)
            {
                printf("Invalid email address  @ should not be more than one .\n");
                return 1; // Prints Invalid if more than 1 @ is present
            }
            if(!isalnum(email[i + 1]))
            {
                printf("Invalid email address.\n");
                return 1; 
            }
        }
        else
        {
            printf("Invalid email address.\n");
            return 1; // if any uppercase or @ is not included or any alphanumeric after @ is invalid
        }
    }

    // Final email format check
    if(!flag || to_count!=1 || strstr(email,".com")==0)
    {
        printf("Invalid email address.\n");
        return 1; // it will check all the the cases if any issue prints invalid
    }
    if(strcmp(".com",strstr(email,".com"))!=0)
    {
        printf("Invalid Email Address ! not to be inluded after .com.\n");
        return 1;
    }

    // Check for duplicate email
    for (i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            printf("Email already exists in Contact list.\n");
            return 1;
        }
    }
    return 0;
}

// Function to create and add a contact to address book
void createContact(AddressBook *addressBook) 
{
    Contact *newContact = &addressBook->contacts[addressBook->contactCount];

    printf("Enter the Name: ");
    scanf(" %[^\n]", newContact->name);  // allows spaces in name

    // Validate phone number input
    char number[11];
    do
    {
        printf("Enter 10-digit Phone Number: ");
        scanf("%s", number);
    } while (validate_number(number, addressBook) != 0);
    strcpy(newContact->number, number);

    // Validate email input
    char email[50];
    do
    {
        printf("Enter Email ID: ");
        scanf("%s", email);
    } while (validate_email(email, addressBook) != 0);
    strcpy(newContact->email, email);
   
    addressBook->contactCount++; // Increment contact count
    printf("Contact added successfully!\n");
}

// Search for a contact by name, number or email
// Function to search for a contact by name, phone number, or email
void searchContact(AddressBook *addressBook) 
{
    char search[50];  // Buffer to store the user's search input

    while (1)  // Infinite loop to allow repeated searches until a contact is not found
    {
        printf("Enter name, phone number, or email to search: ");
        scanf(" %[^\n]", search);  // Read a line of input (including spaces) until newline

        int found = 0;  // Flag to track whether a contact was found

        // Loop through all contacts in the address book
        for (int i = 0; i < addressBook->contactCount; i++) 
        {
            // Check if the search term matches any contact's name, number, or email
            if (strcmp(addressBook->contacts[i].name, search) == 0 ||
                strcmp(addressBook->contacts[i].number, search) == 0 ||
                strcmp(addressBook->contacts[i].email, search) == 0) 
            {
                // If a match is found, print the contact details
                printf("\nContact Found");
                printf("\n------------------------------------------------------------------------------------\n");
                printf("Name : %s | Number : %s | Email : %s", addressBook->contacts[i].name, addressBook->contacts[i].number, addressBook->contacts[i].email);
                printf("\n------------------------------------------------------------------------------------\n");
                found = 1;  // Set the flag to indicate a successful match
            }
        }

        // If no match is found, notify the user and exit the loop
        if (!found) 
        {
            printf("Couldn't find the contact.\n");
            break;  // Exit the while loop
        }
    }
}


// Display all contacts in sorted order by name
// Function to list all contacts in alphabetical order by name
void listContacts(AddressBook *addressBook) 
{
    // Sort contacts alphabetically by name using bubble sort
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        for (int j = i + 1; j < addressBook->contactCount; j++)
        {
            // Compare the names of two contacts
            if (strcmp(addressBook->contacts[i].name, addressBook->contacts[j].name) > 0)
            {
                // Swap contacts if they are out of order
                Contact temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }

    // Display all sorted contacts
    printf("\nContact List\n");
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("\n----------------------------------------------------------------------\n");
        printf("Name : %s | Number : %s | Email : %s", addressBook->contacts[i].name, addressBook->contacts[i].number, addressBook->contacts[i].email);
        printf("\n----------------------------------------------------------------------");
    }
}


// Menu-driven edit contact function
// Function to edit a contact in the address book based on user's choice of search method
void editContact(AddressBook *addressBook)
{
    int choice;  // Variable to store user's menu selection

    // Loop until user chooses to exit
    do 
    {
        // Display menu for selecting search criteria
        printf("\nSearch by:\n");
        printf("1. Name\n2. Number\n3. Email\n4. Exit\n");
        scanf("%d", &choice);  // Read user's choice

        // Variables to store the user input for search
        char name[50], number[11], email[50];

        // Handle user's choice
        switch (choice) 
        {
            case 1:
                // Prompt user to enter name to search for the contact
                // Loop continues as long as `editsearchname()` returns true (contact found and edited)
                do {
                    printf("Enter the name of the contact: ");
                    scanf(" %[^\n]", name);  // Read name input
                } while (editsearchname(name, addressBook));
                break;

            case 2:
                // Prompt user to enter number to search for the contact
                do {
                    printf("Enter the number of the contact: ");
                    scanf(" %s", number);  // Read number input
                } while (editsearchnumber(number, addressBook));
                break;

            case 3:
                // Prompt user to enter email to search for the contact
                do {
                    printf("Enter the email of the contact: ");
                    scanf(" %s", email);  // Read email input
                } while (editsearchemail(email, addressBook));
                break;

            case 4:
                // Exit the edit menu
                printf("Exit\n");
                break;

            default:
                // Handle invalid input
                printf("Invalid choice\n");
        }

    } while (choice != 4);  // Repeat the menu until user chooses to exit
}


// Search by name and edit selected contact
// Function to search and edit a contact by name
int editsearchname(char *name, AddressBook *addressBook)
{
    int i, count = 0;
    int index_arr[50];   // Stores indices of all matching contacts
    int index_choose;    // User's choice of which contact to edit (if multiple matches found)

    // Loop to find all contacts with the matching name
    for (i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcmp(addressBook->contacts[i].name, name) == 0) 
        {
            index_arr[count] = i;  // Store index of matching contact
            count++;               // Count how many matches found

            // Display the matching contact
            printf("\n-------------------------------------------------------------------------------------\n");
            printf("S.no: %d | Name: %s | Phone: %s | Email: %s",count, addressBook->contacts[i].name, addressBook->contacts[i].number,addressBook->contacts[i].email);
            printf("\n-------------------------------------------------------------------------------------\n");
        }
    }

    // If no match was found, inform the user and return 1 to continue searching
    if (count == 0) 
    {
        printf("No contact found with name %s\n", name);
        return 1;
    }

    // Ask user to select which matched contact they want to edit
    printf("Select the contact number to edit (1-%d): ", count);
    scanf("%d", &index_choose);

    // Validate the user’s selection
    if (index_choose < 1 || index_choose > count) 
    {
        printf("Invalid selection.");
        return 1;  // Return 1 to allow another search
    }

    // Get the actual index in the contacts array
    int idx = index_arr[index_choose - 1]; 
    int choice;  // User's choice from the edit menu
    char new_number[11], new_email[50];

    // Edit menu loop
    do 
    {
        // Display editing options
        printf("\nEdit menu:\n1. Edit name\n2. Edit phone number\n3. Edit email\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) 
        {
            case 1:
                // Edit the contact's name
                printf("Enter new name: ");
                scanf(" %[^\n]", addressBook->contacts[idx].name);  // Overwrite existing name
                break;

            case 2:
                // Edit the contact's phone number with validation
                do {
                    printf("Enter new 10-digit phone: ");
                    scanf(" %s", new_number);
                } while (validate_number(new_number, addressBook));  // Repeat until valid
                strcpy(addressBook->contacts[idx].number, new_number);  // Update phone number
                break;

            case 3:
                // Edit the contact's email with validation
                do {
                    printf("Enter new email: ");
                    scanf(" %s", new_email);
                } while (validate_email(new_email, addressBook));  // Repeat until valid
                strcpy(addressBook->contacts[idx].email, new_email);  // Update email
                break;

            case 4:
                // Exit the edit menu
                printf("Exiting edit menu.\n");
                return 0;

            default:
                // Handle invalid menu choice
                printf("Invalid choice.");
        }

    } while (choice != 4);  // Repeat until user chooses to exit

    return 0;  // Exit edit function
}

// Function to search and edit a contact using the phone number
int editsearchnumber(const char *number, AddressBook *addressBook)
{
    int i, found = 0;  // `found` flag to track if contact is found

    // Loop through all contacts in the address book
    for (i = 0; i < addressBook->contactCount; i++)
    {
        // Compare the input number with the contact's number
        if (strcmp(addressBook->contacts[i].number, number) == 0)
        {
            found = 1;  // Contact found
            printf("Contact Found\n");

            // Display the matched contact
            printf("\n-------------------------------------------------------------------------------------\n");
            printf("Name : %s | Number : %s | Email : %s",addressBook->contacts[i].name,addressBook->contacts[i].number,addressBook->contacts[i].email);
            printf("\n--------------------------------------------------------------------------------------");

            int choice;                  // User's menu selection
            char new_number[11];         // Temporary variable to store updated phone number
            char new_email[50];          // Temporary variable to store updated email

            // Editing menu loop
            do 
            {
                // Show menu options
                printf("\n1. Edit name\n2. Edit phone number\n3. Edit email\n4. Exit\n> ");
                scanf("%d", &choice);

                switch (choice) 
                {
                    case 1:
                        // Edit contact's name
                        printf("Enter new name : ");
                        scanf(" %s", addressBook->contacts[i].name);  // Directly update name
                        break;

                    case 2:
                        // Edit contact's phone number with validation
                        do {
                            printf("Enter new phone number : ");
                            scanf(" %s", new_number);
                        } while (validate_number(new_number, addressBook));  // Repeat if invalid
                        strcpy(addressBook->contacts[i].number, new_number);  // Update number
                        break;

                    case 3:
                        // Edit contact's email with validation
                        do {
                            printf("Enter new email : ");
                            scanf(" %s", new_email);
                        } while (validate_email(new_email, addressBook));  // Repeat if invalid
                        strcpy(addressBook->contacts[i].email, new_email);  // Update email
                        break;

                    case 4:
                        // Exit the edit menu
                        printf("Exiting edit menu.\n");
                        break;

                    default:
                        // Handle invalid input
                        printf("Invalid choice.");
                }
            } while (choice != 4);  // Repeat until user chooses to exit the edit menu

            break;  // Exit the loop after editing the found contact
        }
    }

    // If contact was not found, notify the user and return 1 to continue search in the main loop
    if (!found) 
    {
        printf("Contact NOT found.\n");
        return 1;
    }

    return 0;  // Edit successful, return 0 to stop search loop in calling function
}

// Edit contact using email address
// Function to search and edit a contact by email address
int editsearchemail(const char *email, AddressBook *addressBook)
{
    int i, found = 0;  // `found` flag indicates whether the contact was found

    // Loop through the address book to find the matching email
    for (i = 0; i < addressBook->contactCount; i++)
    {
        // Compare input email with current contact's email
        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            found = 1;  // Contact found
            printf("Contact Found\n");

            // Display contact information
            printf("\n-------------------------------------------------------------------------------------\n");
            printf("Name : %s | Number : %s | Email : %s",addressBook->contacts[i].name,addressBook->contacts[i].number,addressBook->contacts[i].email);
            printf("\n-------------------------------------------------------------------------------------");

            int choice;                  // User's edit menu choice
            char new_number[11];         // Temporary storage for updated phone number
            char new_email[50];          // Temporary storage for updated email

            // Loop to present edit options until user exits
            do 
            {
                // Display the edit menu
                printf("\n1. Edit name\n2. Edit phone number\n3. Edit email\n4. Exit\n ");
                scanf("%d", &choice);

                switch (choice) 
                {
                    case 1:
                        // Edit contact's name
                        printf("Enter new name : ");
                        scanf(" %s", addressBook->contacts[i].name);  // Update name directly
                        break;

                    case 2:
                        // Edit contact's phone number with validation
                        do {
                            printf("Enter new phone number : ");
                            scanf(" %s", new_number);
                        } while (validate_number(new_number, addressBook));  // Repeat if invalid
                        strcpy(addressBook->contacts[i].number, new_number);  // Update number
                        break;

                    case 3:
                        // Edit contact's email with validation
                        do {
                            printf("Enter new email : ");
                            scanf(" %s", new_email);
                        } while (validate_email(new_email, addressBook));  // Repeat if invalid
                        strcpy(addressBook->contacts[i].email, new_email);  // Update email
                        break;

                    case 4:
                        // Exit the edit menu
                        printf("Exiting edit menu.\n");
                        break;

                    default:
                        // Handle invalid menu choice
                        printf("Invalid choice.");
                }

            } while (choice != 4);  // Repeat until user selects Exit

            break;  // Exit loop after editing the found contact
        }
    }

    // If no matching email was found, inform the user and return 1 (to allow retry)
    if (!found) 
    {
        printf("Contact NOT found.\n");
        return 1;
    }

    return 0;  // Contact edited successfully
}


// Menu to delete contact using name, number, or email
// Function to delete a contact from the address book based on user's search criteria
void deleteContact(AddressBook *addressBook)
{
    int choice;  // Variable to store user's menu selection

    // Loop to repeatedly prompt the user until they choose to exit
    do 
    {
        // Display the delete menu
        printf("\nSearch & delete by:\n");
        printf("1. Name\n2. Number\n3. Email\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Temporary variables to store search input
        char name[50], number[11], email[50];

        // Handle user's choice
        switch (choice) 
        {
            case 1:  // Delete by name
                do {
                    printf("Enter the name of the contact: ");
                    scanf(" %[^\n]", name);  // Read full line with spaces
                } while (deleteSearchName(name, addressBook));  // Repeat if contact was found and deleted
                break;

            case 2:  // Delete by phone number
                do {
                    printf("Enter the number of the contact: ");
                    scanf(" %[^\n]", number);
                } while (deleteSearchNumber(number, addressBook));  // Repeat if deletion occurred
                break;

            case 3:  // Delete by email
                do {
                    printf("Enter the email of the contact: ");
                    scanf(" %[^\n]", email);
                } while (deleteSearchEmail(email, addressBook));  // Repeat if deletion occurred
                break;

            case 4:
                // Exit the delete menu
                printf("Exit");
                break;

            default:
                // Handle invalid input
                printf("Invalid choice");
        }

    } while (choice != 4);  // Repeat the menu until the user selects Exit
}

// Delete contact by name
// Function to search and delete a contact by name
int deleteSearchName(char name[50], AddressBook *addressBook)
{
    int i, j, count = 0;
    int index_arr[50];  // Stores indices of matching contacts
    int pick;           // User's selected contact to delete

    // Search for all contacts that match the given name
    for (i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcmp(addressBook->contacts[i].name, name) == 0) 
        {
            index_arr[count++] = i;  // Save index of matched contact

            // Display matched contact with a serial number
            printf("\n-------------------------------------------------------------------------------------\n");
            printf("S.no: %d | Name: %s | Phone: %s | Email: %s",count,addressBook->contacts[i].name,addressBook->contacts[i].number,addressBook->contacts[i].email);
            printf("\n-------------------------------------------------------------------------------------");
        }
    }

    // If no contacts were found, inform the user and return 0 (stop deletion loop)
    if (count == 0) 
    {
        printf("No contact found with name %s\n", name);
        return 0;
    }

    // Ask the user to select which matched contact to delete
    printf("\nSelect the serial number to delete (1-%d): ", count);
    scanf("%d", &pick);

    // Validate the user’s selection
    if (pick < 1 || pick > count) 
    {
        printf("Invalid selection\n");
        return 1;  // Return 1 to allow re-trying in the main deleteContact loop
    }

    int idx = index_arr[pick - 1];  // Get the actual index in the contact list

    // Confirm deletion from user
    char resp;
    printf("Delete this contact? (y/n): ");
    scanf(" %c", &resp);

    // If confirmed, delete the contact by shifting elements left
    if (resp == 'y' || resp == 'Y') 
    {
        for (j = idx; j < addressBook->contactCount - 1; j++)
            addressBook->contacts[j] = addressBook->contacts[j + 1];

        addressBook->contactCount--;  // Decrease total contact count
        printf("Contact deleted successfully\n");
    } 
    else 
    {
        printf("Contact not deleted\n");
    }

    return 0;  // Return 0 to stop deletion loop for this name
}

// Delete contact by number
// Function to search and delete a contact by phone number
int deleteSearchNumber(char number[11], AddressBook *addressBook)
{
    int i, j;

    // Loop through all contacts in the address book
    for (i = 0; i < addressBook->contactCount; i++) 
    {
        // If a contact matches the given number
        if (strcmp(addressBook->contacts[i].number, number) == 0) 
        {
            // Display the matched contact
            printf("Contact found:\n");
            printf("\n-------------------------------------------------------------------------------------\n");
            printf("Name : %s | Phone: %s | Email: %s",addressBook->contacts[i].name,addressBook->contacts[i].number,addressBook->contacts[i].email);
            printf("\n-------------------------------------------------------------------------------------");

            // Ask user to confirm deletion
            char resp;
            printf("Delete this contact? (y/n): ");
            scanf(" %c", &resp);

            // If user confirms deletion
            if (resp == 'y' || resp == 'Y') 
            {
                // Shift all subsequent contacts left to overwrite the deleted contact
                for (j = i; j < addressBook->contactCount - 1; j++)
                    addressBook->contacts[j] = addressBook->contacts[j + 1];

                addressBook->contactCount--;  // Decrease contact count
                printf("Contact deleted successfully\n");
            } 
            else 
            {
                // If user declines deletion
                printf("Contact not deleted\n");
            }

            return 0;  // Return 0 after handling one contact (whether deleted or not)
        }
    }

    // If no contact with the given number was found
    printf("Contact not found\n");
    return 1;  // Return 1 to allow another attempt in the main delete loop
}

// Delete contact by email
// Function to search and delete a contact by email address
int deleteSearchEmail(char email[50], AddressBook *addressBook)
{
    int i, j;

    // Loop through all contacts in the address book
    for (i = 0; i < addressBook->contactCount; i++) 
    {
        // Compare each contact's email with the input email
        if (strcmp(addressBook->contacts[i].email, email) == 0) 
        {
            // Contact found — display its details
            printf("Contact found:\n");
            printf("\n-------------------------------------------------------------------------------------\n");
            printf("Name : %s | Phone: %s | Email: %s",addressBook->contacts[i].name,addressBook->contacts[i].number,addressBook->contacts[i].email);
            printf("\n-------------------------------------------------------------------------------------");

            // Ask user to confirm deletion
            char resp;
            printf("Delete this contact? (y/n): ");
            scanf(" %c", &resp);  // Leading space in format string ensures any leftover newline is ignored

            // If user confirms deletion
            if (resp == 'y' || resp == 'Y') 
            {
                // Shift all contacts after the one to delete to the left by one position
                for (j = i; j < addressBook->contactCount - 1; j++)
                    addressBook->contacts[j] = addressBook->contacts[j + 1];

                // Decrement the total contact count
                addressBook->contactCount--;
                printf("Contact deleted successfully\n");
            } 
            else 
            {
                // If deletion is cancelled by the user
                printf("Contact not deleted\n");
            }

            return 0;  // Exit after handling the matched contact
        }
    }

    // If no contact with the given email was found
    printf("Contact not found\n");
    return 1;  // Return 1 to indicate failure (to trigger retry in main delete loop)
}
