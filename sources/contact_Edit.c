#include<stdio.h>
#include<string.h>

#include "contact.h"
#include "additional.h"
#include "string_labels.h"

/*
 *This function is used edit a contact by name. If multiple contacts with the same name is found, a phone number is requested.
 **/
void editContactByName(AddressBook *addressBook)
{
    int found = 0;
    char name[50];
    Contact *contacts[addressBook->contactCount];
    showSubHeader("Search By Name and Edit",'_',1);
    getString("Enter the name of the contact",name);

    for (int i=0;i<addressBook->contactCount;i++)
    {
        if (strcmp(addressBook->contacts[i].name,name)==0)
        {
            contacts[found] = &addressBook->contacts[i];
            ++found;

        }
    }

    switch (found)
    {
        case 0:
            showMessage(ERROR_NAME_NOT_FOUND);
            break;

        case 1:

            editContactDetails(contacts[0]);
            break;

        default:
            char phone[20];
            getNumber("Multiple contacts with the same name was found. Please also enter the phone number",phone);
            for (int i=0;i<addressBook->contactCount;i++)
            {
                if (strcmp(addressBook->contacts[i].phone,phone)==0)
                {
                    editContactDetails(contacts[i]);
                    return;
                }
            }

            showMessage(ERROR_PHONE_NOT_FOUND);
    }

}

/*
 *This function is used to edit a contact by providing the phone number associated with it.
 */
void editContactByPhone(AddressBook *addressBook)
{
    int found = 0;
    char phone[100];
    showSubHeader("Search By Phone number and Edit",'_',1);
    getNumber("Enter the phone number of the contact",phone);
    for (int i=0;i<addressBook->contactCount;i++)
    {
        if (strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            found = 1;
            editContactDetails(&addressBook->contacts[i]);
        }
    }

    if (!found)
    {
        showMessage(ERROR_PHONE_NOT_FOUND);
    }
}

/*
 * If the user wants to edit a contact by providing his/her mail address, this function gets invoked.
 **/
void editContactByEMail(AddressBook *addressBook)
{
    int found = 0;
    char email[100];
    showSubHeader("Search By E-Mail Address and Edit",'_',1);
    getString("Enter the E-Mail address of the contact",email);
    for (int i=0;i<addressBook->contactCount;i++)
    {
        if (strcmp(addressBook->contacts[i].email,email)==0)
        {
            found = 1;
            showSubHeader(addressBook->contacts[i].email,'*',1);
            printf("%s\t\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].email);
        }
    }

    if (!found)
    {
        showMessage(ERROR_EMAIL_NOT_FOUND);
    }
}

/*
 * Once the contact whose details need to be changed have been identified, this function is invoked to find out the
 * particulars of the contact which the user desires to change.
 */
void editContactDetails(Contact *contact)
{
    char header[200]="Editing details of ";
    strcat(header,contact->name);
    showSubHeader(header,'*',1);
    showSubHeader("Select an option below : ",'-',1);
    showMessage("1. Edit Name");
    showMessage("2. Edit Phone Number");
    showMessage("3. Edit E-Mail Adddress");

    select_choice:
    switch (get_choice())
    {
        case 1:
            char name[50];
            getString("Enter a new name for this contact",name);
            strcpy(contact->name,name);
            break;
        case 2:
            char phone[20];
            getString("Enter a new phone number for this contact",phone);
            strcpy(contact->phone,phone);
            break;
        case 3:
            char email[50];
            getString("Enter a new E-mail address for this contact",email);
            strcpy(contact->email,email);
            break;
        default:
            showMessage(INVALID_OPTION);
            goto select_choice;
    }

    showMessage(CONTACT_CHANGED_SUCCESSFULLY);

}