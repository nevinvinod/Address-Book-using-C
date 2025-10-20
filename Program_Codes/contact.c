#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
//gcc *.c -o addressbook && ./addressbook
//cd "Project 1/AddressBook/AddressBook-NewDesign"
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    char sort;
    int choice;

    printf("\nContact List\n\n");
    printf("--------------------------------------------------------------------------------------\n");
    printf("| Contact  | Name                 | Phone           | Email                          |\n");
    printf("--------------------------------------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        printf("| %-8d | %-20s | %-15s | %-30s |\n",i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    printf("--------------------------------------------------------------------------------------\n\n");
    printf("\nDo you want to sort the list & view (Y/N): ");
    scanf(" %c", &sort);

    if (sort == 'Y' || sort == 'y')
    {
        printf("Sort List by: [1 Name]  [2 Phone]  [3 Email] ---> ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                for (int i = 0; i < addressBook->contactCount - 1; i++) 
                {
                    for (int j = i + 1; j < addressBook->contactCount; j++) 
                    {
                        if (strcasecmp(addressBook->contacts[i].name, addressBook->contacts[j].name) > 0) 
                        {
                            Contact temp = addressBook->contacts[i];
                            addressBook->contacts[i] = addressBook->contacts[j];
                            addressBook->contacts[j] = temp;
                        }
                    }
                }
                printf("\nSorted by Name\n");
                break;

            case 2:
                for (int i = 0; i < addressBook->contactCount - 1; i++) 
                {
                    for (int j = i + 1; j < addressBook->contactCount; j++) 
                    {
                        if (strcasecmp(addressBook->contacts[i].phone, addressBook->contacts[j].phone) > 0) 
                        {
                            Contact temp = addressBook->contacts[i];
                            addressBook->contacts[i] = addressBook->contacts[j];
                            addressBook->contacts[j] = temp;
                        }
                    }
                }
                printf("\nSorted by Phone\n");
                break;

            case 3:
                for (int i = 0; i < addressBook->contactCount - 1; i++) 
                {
                    for (int j = i + 1; j < addressBook->contactCount; j++) 
                    {
                        if (strcasecmp(addressBook->contacts[i].email, addressBook->contacts[j].email) > 0) 
                        {
                            Contact temp = addressBook->contacts[i];
                            addressBook->contacts[i] = addressBook->contacts[j];
                            addressBook->contacts[j] = temp;
                        }
                    }
                }
                printf("\nSorted by Email\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
                return;
        }

        printf("\nSorted Contact List\n\n");
        printf("--------------------------------------------------------------------------------------\n");
        printf("| Contact  | Name                 | Phone           | Email                          |\n");
        printf("--------------------------------------------------------------------------------------\n");

        for (int i = 0; i < addressBook->contactCount; i++) 
        {
            printf("| %-8d | %-20s | %-15s | %-30s |\n",
                   i+1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }
        printf("--------------------------------------------------------------------------------------\n");
    }
    else if (sort == 'N' || sort == 'n')
    {
        return;
    }
    else
    {
        return;
    }
}


void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char name[20],phone[20],email[20];
    int i=0,j=0,k=0;
    Contact newContact;
    while(!i)
    {
        int flag=0;
        printf("[Enter name] ");
        scanf(" %[^\n]",name);
        for (int i = 0; name[i] != '\0'; i++) {
            if (!isalpha(name[i]) && name[i] != ' ') 
            {
                flag = 1;
                break;
            }
        }

        if (flag) 
        {
            printf("Invalid Name. Name should contain alphabets only!\n");
        } 
        else 
        {
            strcpy(newContact.name, name);
            i = 1;
        }
    }

    while(!j)
    {
        int flag=0;
        printf("[Enter phone]  ");
        scanf(" %[^\n]",phone);
        for (int i = 0; phone[i] != '\0'; i++) 
        {
            if (!isdigit(phone[i]) && phone[i] != ' ') 
            {
                flag = 1;
                break;
            }
        }

        if (flag==1) 
        {
            printf("Invalid Number. Number should contain digits only!\nNumber should be between 0 & 9.Try Again\n");
        }
        else if (strlen(phone) != 10)
        {
            printf("Number limit should be 10 Digits.Try Again\n");
        }
        else 
        {
            strcpy(newContact.phone, phone);
            j = 1;
        }
    }

    while(!k)
    {
        int flag=0;
        printf("[Enter email]  ");
        scanf(" %[^\n]",email);
        if (!strchr(email, '@') || !strchr(email, '.') || strchr(email, ' '))
        {
            printf("Invalid Email. Email must contain '@' and '.' and must not contain spaces!\n");
        }
        else
        {
            strcpy(newContact.email, email);
            k = 1;
        }
    }
    printf("\n[ Contact Created Successfully ]\n");
    addressBook->contacts[addressBook->contactCount] = newContact;
    addressBook->contactCount++;
    
}

void searchContact(AddressBook *addressBook) 
{
    char search[50];
    int temp;
    int found = 0;

    printf("Search contact by: [1 Name]  [2 Phone]  [3 Email] ---> ");
    scanf("%d", &temp);

    printf("Enter to search: ");
    scanf(" %[^\n]", search);

    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        int flag = 0;

        switch (temp) 
        {
            case 1:
                if (strcasestr(addressBook->contacts[i].name, search) != NULL)
                    flag = 1;
                break;
            case 2:
                if (strcmp(addressBook->contacts[i].phone, search) == 0)
                    flag = 1;
                break;
            case 3:
                if (strcasestr(addressBook->contacts[i].email, search) != NULL)
                    flag = 1;
                break;
            default:
                printf("[  Invalid search option  ]\n");
                return;
        }

        if (flag) 
        {
            found = 1;
            printf("\n[ Contact Found ]\n[ Name: %s    Phone: %s   Email: %s  ]\n\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
    }

    if (found==0) 
    {
        printf("[  Contact not found!  ]\n");
    }
}

void editContact(AddressBook *addressBook) 
{
    char search[50];
    int searchOption, temp;
    int found = 0;

    printf("Search contact by: [1 Name]  [2 Phone] [3 Email]---> ");
    scanf("%d", &searchOption);

    printf("Enter the value to search: ");
    scanf(" %[^\n]", search);

    for(int i = 0; i < addressBook->contactCount; i++) 
    {
        int flag = 0;
        
        switch(searchOption) 
        {
            case 1:
                if(strcasestr(addressBook->contacts[i].name, search) != NULL)
                    flag = 1;
                break;
            case 2:
                if(strcmp(addressBook->contacts[i].phone, search) == 0)
                    flag = 1;
                break;
            case 3:
                if(strcasestr(addressBook->contacts[i].email, search) != NULL)
                    flag = 1;
                break;
            default:
                printf("Invalid search option\n");
                return;
        }

        if(flag==1) 
        {
            found = 1;
            printf("[  Contact found  ]\n[  Name: %s  Phone: %s  Email: %s  ]\n",addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            printf("Enter what do you want to edit: [1 Name]  [2 Phone]  [3 Email]\n");
            scanf("%d", &temp);

            switch(temp) {
                case 1:
                    printf("Enter new name: ");
                    scanf(" %[^\n]", addressBook->contacts[i].name);
                    break;
                case 2:
                    printf("Enter new number: ");
                    scanf(" %[^\n]", addressBook->contacts[i].phone);
                    break;
                case 3:
                    printf("Enter new email: ");
                    scanf(" %[^\n]", addressBook->contacts[i].email);
                    break;
                default:
                    printf("Invalid option\n");
            }

            printf("[  Contact updated successfully!  ]\n");
            break;
        }
    }

    if(!found) 
    {
        printf("[  Contact not found.  ]\n");
    }
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    char name[20];
    int flag=0,choice;
    printf("Search for Deleting contact by: [1 Name]  [2 Phone]  [3 Email] ");
    scanf(" %d",&choice);
    printf("Enter to find and delete: ");
    scanf(" %[^\n]",name);
    switch(choice)
    {
            case 1:
                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcasestr(addressBook->contacts[i].name,name) != 0)
                    {
                        printf("\n\n[  Contact Found --> Name: %s   Phone: %s  Email: %s  ]\n\n",addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        for(int j=i; j< addressBook->contactCount; j++)
                        {
                            addressBook->contacts[j]=addressBook->contacts[j+1];
                        }
                        flag=1;
                        addressBook->contactCount--;
                        printf("\n\n[  Contact Deleted Succesfully  ]\n\n");
                        break;
                    }
                }
            case 2:
                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcasestr(addressBook->contacts[i].phone,name) != 0)
                    {
                        printf("\n\n[  Contact Found --> Name: %s   Phone: %s  Email: %s  ]\n\n",addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        for(int j=i; j< addressBook->contactCount; j++)
                        {
                            addressBook->contacts[j]=addressBook->contacts[j+1];
                        }
                        flag=1;
                        addressBook->contactCount--;
                        printf("\n\n[  Contact Deleted Succesfully  ]\n\n");
                        break;
                    }
                }
            case 3:
                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcasestr(addressBook->contacts[i].email,name) != 0)
                    {
                        printf("\n\n[  Contact Found --> Name: %s   Phone: %s  Email: %s  ]\n\n",addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        for(int j=i; j< addressBook->contactCount; j++)
                        {
                            addressBook->contacts[j]=addressBook->contacts[j+1];
                        }
                        flag=1;
                        addressBook->contactCount--;
                        printf("\n\n[  Contact Deleted Succesfully  ]\n\n");
                        break;
                    }
                }
    }
    if(flag==0)
    {
            printf("\n\n[  Contact not found  ]\n\n");
    }
}
