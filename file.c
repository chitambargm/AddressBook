#include <stdio.h>
#include "file.h"

// Function to save all contacts from the address book to a CSV file
void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fptr;

    // Open the file "contacts.csv" in write mode
    fptr = fopen("contacts.csv", "w");

    // Check if the file was opened successfully
    if (fptr == NULL)
    {
        printf("\n***Failed to open the file***\n");
        return;  // Exit the function if file could not be opened
    }

    // Write the total number of contacts as the first line in the file
    fprintf(fptr, "#%d\n", addressBook->contactCount);

    int i = 0;

    // Loop through all contacts in the address book
    while (i < addressBook->contactCount)
    {
        // Write each contact's details in CSV format: name,number,email
        fprintf(fptr, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].number, addressBook->contacts[i].email);
        i++;  // Move to the next contact
    }

    // Close the file to save changes and free resources
    fclose(fptr);
}


// Function to load contacts from a CSV file into the address book
void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fptr;
    int i;

    // Open the "contacts.csv" file in read mode
    fptr = fopen("contacts.csv", "r");

    // Check if the file opened successfully
    if (fptr == NULL)
    {
        printf("\n***Failed to open the file***\n");
        return;  // Exit if the file cannot be opened
    }


    // Write the total number of contacts as the first line in the file
    fscanf(fptr, "#%d\n", &addressBook->contactCount);

    // Read contacts line by line until EOF or format mismatch occurs
    for(i = 0; i < addressBook -> contactCount; i++)
    {
        // Read a line with 3 comma-separated values: name, number, email
        // %[^,] reads until comma, %[^\n] reads until newline
        int count = fscanf(fptr, "%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].number,addressBook->contacts[i].email);
    }

    // Close the file to free resources
    fclose(fptr);
}
