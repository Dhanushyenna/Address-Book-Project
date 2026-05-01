/*
Title:Address Book Project
operations: search,create,edit,delete,list all,save,exit
Description: This file contains all the function definitions and logic to execute various operations
based on user's choice i.e Create Contact,list Contacts,search Contacts,edit Contacts,delete Contacts
*/

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    printf("\n-------------------------------------------------------------------------\n");
    printf("                         Contact List (%d)\n", addressBook->contactCount);
    printf("-------------------------------------------------------------------------\n");
    printf("| %-5s | %-20s | %-12s | %-25s |\n", "S.No", "Name", "Phone", "Email");
    printf("-------------------------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("| %-5d | %-20s | %-12s | %-25s |\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("-------------------------------------------------------------------------\n");
}

void initialize(AddressBook *addressBook)k
{
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    printf("\nSaving contacts...\n");
    saveContactsToFile(addressBook);
    printf("Contacts saved successfully.\n");
    printf("Exiting the program.\n");
    exit(EXIT_SUCCESS);
}

void createContact(AddressBook *addressBook)
{
    printf("\n============================================================\n");
    printf("                          Add New Contact\n");
    printf("============================================================\n");

    addressBook->contactCount--;

    /* ---------------- NAME INPUT ---------------- */
    while (1)
    {
        char new_con[50];
        printf("\nEnter name: ");
        getchar();
        scanf("%[^\n]", new_con);

        int not_aplha = 0, upper_case = 0, i = 0;
        while (new_con[i] != '\0')
        {
            if (new_con[i] != ' ' && (!isalpha(new_con[i])))
                not_aplha++;
            if (isupper(new_con[i]))
                upper_case++;
            i++;
        }

        if (not_aplha == 0 && upper_case <= 2)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].name, new_con);
            printf("Name saved successfully.\n");
            break;
        }
        else
        {
            printf("Invalid name. Please use alphabetic characters only.\n");
        }
    }

    /* ---------------- PHONE INPUT ---------------- */
    while (1)
    {
        printf("\nEnter phone number (10 digits): ");
        char new_pho[50];
        getchar();
        scanf("%s", new_pho);

        int j = 0, not_digit = 0, f1 = 0, flag = 0;

        while (new_pho[j] != '\0')
        {
            if (!isdigit(new_pho[j]))
                not_digit++;
            j++;
        }

        if (not_digit == 0 && strlen(new_pho) == 10)
            flag = 1;
        else
            printf("Invalid phone number. Enter digits only.\n");

        int fl2 = 0;
        if (flag == 1)
        {
            int i = 0;
            while (i < addressBook->contactCount)
            {
                if (strcmp(addressBook->contacts[i].phone, new_pho) == 0)
                {
                    f1 = 1;
                    printf("This number already exists. Enter a different number.\n");
                    break;
                }
                i++;
            }
            if (f1 == 0)
            {
                fl2 = 1;
                strcpy(addressBook->contacts[addressBook->contactCount].phone, new_pho);
                printf("Phone number saved successfully.\n");
            }
        }
        if (fl2 == 1)
            break;
    }

    /* ---------------- EMAIL INPUT ---------------- */
    while (1)
    {
        printf("\nEnter email address: ");
        char new_email[50];
        getchar();
        scanf("%[^\n]", new_email);

        int j = 0, flag = 0, f1 = 0, space = 0, gmail = 0, upper = 0, spec_count = 0;
        int l = strlen(new_email);

        if (l > 10 && strstr(new_email, "@gmail.com") && new_email[l - 10] == '@')
            gmail = 1;

        for (int j = 0; j < l; j++)
        {
            if (!(islower(new_email[j]) || isdigit(new_email[j]) ||
                  new_email[j] == '.' || new_email[j] == '_' || new_email[j] == '@'))
                spec_count = 1;
        }

        while (new_email[j] != '\0')
        {
            if (new_email[j] == ' ')
                space = 1;
            if (isupper(new_email[j]))
                upper = 1;
            j++;
        }

        if (gmail == 1 && upper == 0 && space == 0 && spec_count == 0)
            flag = 1;
        else
            printf("Invalid email. Please enter a valid Gmail address.\n");

        int fl2 = 0;
        if (flag == 1)
        {
            int i = 0;
            while (i < addressBook->contactCount)
            {
                if (strcmp(addressBook->contacts[i].email, new_email) == 0)
                {
                    f1 = 1;
                    printf("This email already exists. Enter a different one.\n");
                    break;
                }
                i++;
            }
            if (f1 == 0)
            {
                fl2 = 1;
                strcpy(addressBook->contacts[addressBook->contactCount].email, new_email);
                printf("Email saved successfully.\n");
                printf("Contact added successfully.\n");
            }
        }
        if (fl2 == 1)
            break;
    }

    addressBook->contactCount++;
}

void searchContact(AddressBook *addressBook, int *count, int arr[])
{
    printf("\n============================================================\n");
    printf("                          Search Contact\n");
    printf("============================================================\n");

    int a;
    char search[50];

    printf("Search by:\n 1. Name\n 2. Phone number\n 3. Email\n");
    printf("Enter option: ");
    scanf("%d", &a);
    printf("Enter search text: ");
    scanf("%s", search);

    switch (a)
    {
    case 1:
    {
        int flag = 0, i = 0;
        while (i < addressBook->contactCount)
        {
            if (strcasestr(addressBook->contacts[i].name, search) != NULL)
            {
                flag = 1;
                arr[*count] = i;
                (*count)++;
                printf("\n%d. %s  %s  %s\n", *count,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
            }
            i++;
        }
        if (flag == 0)
            printf("No matching contact found.\n");
        break;
    }

    case 2:
    {
        int flag = 0, i = 0;
        while (i < addressBook->contactCount)
        {
            if (strcmp(search, addressBook->contacts[i].phone) == 0)
            {
                flag = 1;
                arr[*count] = i;
                (*count)++;
                printf("\n%d. %s  %s  %s\n", *count,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
                break;
            }
            i++;
        }
        if (flag == 0)
            printf("No matching contact found.\n");
        break;
    }

    case 3:
    {
        int flag = 0, i = 0;
        while (i < addressBook->contactCount)
        {
            if (strcmp(search, addressBook->contacts[i].email) == 0)
            {
                flag = 1;
                arr[*count] = i;
                (*count)++;
                printf("\n%d. %s  %s  %s\n", *count,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
                break;
            }
            i++;
        }
        if (flag == 0)
            printf("No matching contact found.\n");
        break;
    }

    default:
        printf("Invalid option. Please enter 1, 2 or 3.\n");
    }
}

void editContact(AddressBook *addressBook)
{
    printf("\n============================================================\n");
    printf("                           Edit Contact\n");
    printf("============================================================\n");

    int count = 0;
    int arr[10];
    searchContact(addressBook, &count, arr);

    printf("\nEnter the serial number to edit: ");
    int op;
    scanf("%d", &op);

    int m = arr[op - 1];

    printf("\nEdit:\n 1. Name\n 2. Phone\n 3. Email\n");
    printf("Enter option: ");
    int option;
    scanf("%d", &option);

    switch (option)
    {
    case 1:
    {
        while (1)
        {
            char new_con[50];
            printf("\nEnter new name: ");
            getchar();
            scanf("%[^\n]", new_con);

            int not_aplha = 0, upper_case = 0, i = 0;

            while (new_con[i] != '\0')
            {
                if (new_con[i] != ' ' && (!isalpha(new_con[i])))
                    not_aplha++;
                if (isupper(new_con[i]))
                    upper_case++;
                i++;
            }

            if (not_aplha == 0 && upper_case <= 2)
            {
                strcpy(addressBook->contacts[m].name, new_con);
                printf("Name updated successfully.\n");
                break;
            }
            else
                printf("Invalid name. Please use alphabetic characters only.\n");
        }
        break;
    }

    case 2:
    {
        while (1)
        {
            printf("\nEnter new phone number: ");
            char new_pho[50];
            getchar();
            scanf("%s", new_pho);

            int j = 0, not_digit = 0, f1 = 0, flag = 0;

            while (new_pho[j] != '\0')
            {
                if (!isdigit(new_pho[j]))
                    not_digit++;
                j++;
            }

            if (not_digit == 0 && strlen(new_pho) == 10)
                flag = 1;
            else
                printf("Invalid phone number. Enter digits only.\n");

            int fl2 = 0;
            if (flag == 1)
            {
                int i = 0;
                while(i < addressBook->contactCount)
                {
                    if (strcmp(addressBook->contacts[i].phone, new_pho) == 0)
                    {
                        f1 = 1;
                        printf("This phone number already exists. Enter a different number.\n");
                        break;
                    }
                    i++;
                }
                if (f1 == 0)
                {
                    fl2 = 1;
                    strcpy(addressBook->contacts[m].phone, new_pho);
                    printf("Phone number updated successfully.\n");
                }
            }
            if (fl2 == 1)
                break;
        }
        break;
    }

    case 3:
    {
        while (1)
        {
            printf("\nEnter new email: ");
            char new_email[50];
            getchar();
            scanf("%[^\n]", new_email);

            int j = 0, flag = 1, f1 = 0, space = 0, gmail = 0, upper = 0, spec_count = 0;
            int l = strlen(new_email);

            if (l > 10 && strstr(new_email, "@gmail.com") && new_email[l - 10] == '@')
                gmail = 1;

            while (new_email[j] != '\0')
            {
                if (new_email[j] == ' ')
                    space = 1;
                if (isupper(new_email[j]))
                    upper = 1;
                j++;
            }

            for (int j = 0; j < l; j++)
            {
                if (!(islower(new_email[j]) || isdigit(new_email[j]) ||
                      new_email[j] == '.' || new_email[j] == '_' || new_email[j] == '@'))
                    spec_count = 1;
            }

            if (!(gmail == 1 && upper == 0 && space == 0 && spec_count == 0))
            {
                printf("Invalid email. Please enter a valid Gmail address.\n");
                flag = 0;
            }

            int fl2 = 0;
            if (flag == 1)
            {
                int i = 0;
                while (i < addressBook->contactCount)
                {
                    if (strcmp(addressBook->contacts[i].email, new_email) == 0)
                    {
                        f1 = 1;
                        printf("This email already exists. Enter a different one.\n");
                        break;
                    }
                    i++;
                }
                if (f1 == 0)
                {
                    fl2 = 1;
                    strcpy(addressBook->contacts[m].email, new_email);
                    printf("Email updated successfully.\n");
                }
            }
            if (fl2 == 1)
                break;
        }
        break;
    }

    default:
        printf("Invalid option. Please enter 1, 2, or 3.\n");
    }
}

void deleteContact(AddressBook *addressBook)
{
    printf("\n============================================================\n");
    printf("                          Delete Contact\n");
    printf("============================================================\n");

    int count = 0;
    int arr[10];
    searchContact(addressBook, &count, arr);

    printf("\nEnter the serial number to delete: ");
    int op;
    scanf("%d", &op);

    int m = arr[op - 1];

    getchar();
    char confirm;

    printf("\nSelected contact:\n");
    printf("%s  %s  %s\n",
           addressBook->contacts[m].name,
           addressBook->contacts[m].phone,
           addressBook->contacts[m].email);

    printf("Are you sure you want to delete this contact? (y/n): ");
    scanf("%c", &confirm);

    if (confirm == 'y' || confirm == 'Y')
    {
        for (int i = m; i < addressBook->contactCount - 1; i++)
            addressBook->contacts[i] = addressBook->contacts[i + 1];

        addressBook->contactCount--;
        printf("Contact deleted successfully.\n");
    }
    else if (confirm == 'n' || confirm == 'N')
    {
        printf("Deletion cancelled. Contact not removed.\n");
    }
    else
    {
        printf("Invalid input. Deletion aborted.\n");
    }
}
