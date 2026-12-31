#include <stdio.h>
#include "file.h"
#include <string.h>
#include <stdlib.h>
int getvalidname(char *str);
int getvalidphone(char *str, AddressBook *addressBook);
int getvalidemail(char *str, AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook)
{
    // Open the file in write mode to save all contacts
    FILE *fp = fopen("contacts.txt", "w");

    // Check whether the file opened successfully
    if(fp == NULL)
    {
        printf("Error opening file\n");
        return;
    }

    // Store the total number of contacts as the first line
    fprintf(fp,"%d\n",addressBook->contactCount);

    // Write each contact's details to the file
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp,"%s\t%s\t%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    // Close the file after saving
    fclose(fp);

    printf("Contacts saved successfully.\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    // Open the contacts file in read mode
    FILE *fp = fopen("contacts.txt", "r");

    // Check whether the file exists
    if(fp == NULL)
    {
        printf("No saved contacts found.\n");
        return;
    }

    int total;

    // Read the total number of contacts stored in the file
    fscanf(fp, "%d", &total);

    char name[50], phone[20], email[50];

    // Reset the contact count before loading
    addressBook->contactCount = 0;

    // Read each contact one by one
    for(int i = 0; i < total; i++)
    {
        // Read name, phone number and email from the file
        fscanf(fp, "%s %s %s", name, phone, email);

        // Validate the contact before adding it
        if(getvalidname(name) == 0 &&
           getvalidphone(phone, addressBook) == 0 &&
           getvalidemail(email, addressBook) == 0)
        {
            // Copy the validated contact into the address book
            strcpy(addressBook->contacts[addressBook->contactCount].name, name);
            strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
            strcpy(addressBook->contacts[addressBook->contactCount].email, email);

            // Increment the contact count
            addressBook->contactCount++;
        }
        else
        {
            // Skip invalid contacts present in the file
            printf("Invalid contact skipped: %s\n", name);
        }
    }

    // Close the file after loading
    fclose(fp);

    printf("Contacts loaded successfully.\n");
}