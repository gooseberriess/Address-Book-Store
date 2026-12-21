#include<stdio.h>
#include<string.h>

#include "contact.h"
#include "additional.h"
#include "string_labels.h"

/*
 * This function allows a user to delete a contact by name. If multiple contacts bear the same name, additional particulars
 * are required from the user. The function needs a pointer to a variable of type AddressBook.
 *
 **/
void deleteContactByName(AddressBook *addressBook)
{
    int found = 0;
    char name[50];
    Contact contacts[addressBook->contactCount];
    showSubHeader("Search By Name and delete", '_', 1);
    getString("Enter the name of the contact", name);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].name, name) == 0)
        {
            contacts[found] = addressBook->contacts[i];
            ++found;
        }
    }

    switch (found)
    {
        case 0:
            showMessage(ERROR_NAME_NOT_FOUND);
            break;

        case 1:

            deleteContactDetails(addressBook, contacts[0], 1);
            break;

        default:
            char phone[20];
            getNumber(INFO_MULTIPLE_CONTACTS_FOUND, phone);
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].phone, phone) == 0)
                {
                    deleteContactDetails(addressBook, contacts[i], 2);
                    return;
                }
            }

            showMessage(ERROR_PHONE_NOT_FOUND);
    }
}

/*
 * This function allows a user to delete a contact by phone number.
 * The function needs a pointer to a variable of type AddressBook.
 **/

void deleteContactByPhone(AddressBook *addressBook)
{
    int found = 0;
    char phone[100];
    showSubHeader("Search By Phone number and delete", '_', 1);
    getNumber("Enter the phone number of the contact", phone);
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            found = 1;
            deleteContactDetails(addressBook, addressBook->contacts[i], 2);
        }
    }

    if (!found)
    {
        showMessage(ERROR_PHONE_NOT_FOUND);
    }
}

/*
 * This function allows a user to delete a contact by email id.
 * The function needs a pointer to a variable of type AddressBook.
 **/
void deleteContactByEMail(AddressBook *addressBook)
{
    int found = 0;
    char email[100];
    showSubHeader("Search By E-Mail Address and delete", '_', 1);
    getString("Enter the E-Mail address of the contact", email);
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            found = 1;
            deleteContactDetails(addressBook, addressBook->contacts[i], 3);
        }
    }

    if (!found)
    {
        showMessage(ERROR_EMAIL_NOT_FOUND);
    }
}

/*
 * This is a general function to delete a contact by name, email id or a phone number. It must never be used directly, particularly when
 * there more than one name with different particulars.
 *
 * The function takes a pointer to a variable of type AddressBook, a contact of type Contact and integer code called type
 **/
void deleteContactDetails(AddressBook *addressBook, Contact contact, int type)
{
    int wr_ctr = 0;

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        switch (type)
        {
            case 1: {
                if (strcmp(addressBook->contacts[i].name, contact.name) == 0)
                {
                    continue;
                }
            }
            break;

            case 2: {
                if (strcmp(addressBook->contacts[i].phone, contact.phone) == 0)
                {
                    continue;
                }
            }
            break;

            case 3: {
                if (strcmp(addressBook->contacts[i].email, contact.email) == 0)
                {
                    continue;
                }
            }
            break;

            default:
                ;
        }

        addressBook->contacts[wr_ctr] = addressBook->contacts[i];
        ++wr_ctr;
    }

    --addressBook->contactCount;

    showMessage("The selected contact was deleted successfully.");
}
