#include<stdio.h>
#include<string.h>

#include "contact.h"
#include "additional.h"
#include "string_labels.h"

/*
 * Allows searching for a contact by his/her name. If multiple contacts with the same name is found, then a phone number is required for
 * proper identification of the contact. If the contact could not be found, it is informed to the user.
 */
void searchContactByName(const AddressBook *addressBook)
{
    int found = 0;
    char name[100];
    Contact contacts[addressBook->contactCount];
    showSubHeader("Searching By Name",'_',1);
    getString("Enter the name of the contact",name);

    for (int i=0;i<addressBook->contactCount;i++)
    {
        if (strcmp(addressBook->contacts[i].name,name)==0)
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
            showSubHeader(contacts[0].name,'*',1);
            //printf("\n%s\t\t%s\n",contacts[0].phone,contacts[0].email);
            displayContacts(&contacts[0],1);
            break;

        default:
            char phone[20];
            getNumber("Multiple contacts with the same name was found. Please also enter the phone number",phone);
            for (int i=0;i<addressBook->contactCount;i++)
            {
                if (strcmp(addressBook->contacts[i].phone,phone)==0)
                {
                    showSubHeader(addressBook->contacts[i].name,'*',1);
                    //printf("%s\t\t%s\n", contacts[i].phone,contacts[i].email);
                    displayContacts(&addressBook->contacts[i],1);
                    return;
                }
            }

            showMessage(ERROR_PHONE_NOT_FOUND);
    }

}

// This function allows searching by a contact's phone number. If the number does not exist, the user is notified of this fact.
void searchContactByPhone(const AddressBook *addressBook)
{
    int found = 0;
    char phone[100];
    showSubHeader("Searching By Phone number",'_',1);
    getNumber("Enter the phone number of the contact",phone);
    for (int i=0;i<addressBook->contactCount;i++)
    {
        if (strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            found = 1;
            showSubHeader(addressBook->contacts[i].name,'*',1);
            //printf("%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].email);
            displayContacts(&addressBook->contacts[i],1);
        }
    }

    if (!found)
    {
        showMessage(ERROR_PHONE_NOT_FOUND);
    }
}

// This function searches a contact by an email address. If a contact is not found, this fact is notified to the user.
void searchContactByEMail(const AddressBook *addressBook)
{
    int found = 0;
    char email[100];
    showSubHeader("Searching By E-Mail Address",'_',1);
    getString("Enter the E-Mail address of the contact",email);
    for (int i=0;i<addressBook->contactCount;i++)
    {
        // Loop through the mail addresses in the contact, when specified mail address is found display the contact details.
        if (strcmp(addressBook->contacts[i].email,email)==0)
        {
            found = 1;
            showSubHeader(addressBook->contacts[i].name,'*',1);
            //printf("%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].email);
            displayContacts(&addressBook->contacts[i],1);
        }
    }

    if (!found)
    {
        showMessage(ERROR_EMAIL_NOT_FOUND);
    }
}

// If a phone number is already used by a contact, this function indicates that by returning a 1 else it returns 0.
int isPhoneAlreadyUsed(const AddressBook *addressBook, const char *phone)
{
    for (int i=0;i<addressBook->contactCount;i++)
    {
        if (strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            showMessage(ERROR_PHONE_NUMBER_ALREADY_USED);
            displayContacts(&addressBook->contacts[i],1);
            return 1;
        }
    }

    return 0;
}
// If an email address is already used by a contact, this function indicates that by returning 1 else it returns 0.
int isEMailAlreadyUsed(const AddressBook *addressBook, const char *email)
{
    for (int i=0;i<addressBook->contactCount;i++)
    {
        if (strcmp(addressBook->contacts[i].email,email)==0)
        {
            showMessage(ERROR_EMAIL_ADDRESS_ALREADY_USED);
            displayContacts(&addressBook->contacts[i],1);
            return 1;
        }
    }

    return 0;
}