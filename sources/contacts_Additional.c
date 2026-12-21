#include<stdio.h>
#include<string.h>
#include "contact.h"

// If the addressbook is empty then return a 1 else return 0.
int isAddressBookEmpty(const AddressBook *addressBook)
{
    if (addressBook == nullptr) return 1;
    if (addressBook->contactCount == 0) return 1;

    return 0;
}

/*
 * This function will display one or more contacts in a tabular format.
 */
void displayContacts(const Contact *contact,int size)
{
    unsigned int w_Name = 0;
    unsigned int w_EMail = 0;
    unsigned int w_Phone = 0;

    if (size == 1)
    {
        w_Name = strlen(contact->name);
        w_EMail = strlen(contact->email);
        w_Phone = strlen(contact->phone);

        //printf("\n");
        //for (unsigned int i = 0; i < (w_Name+w_EMail+w_Phone+3); i++)printf("-");
        printf("|%-*s | %-*s | %-*s |\n",(w_Name+1),"",(w_EMail+1),"",(w_Phone+1),"");
        printf("|%-*s | %-*s | %-*s |\n",(w_Name+1),contact->name,(w_EMail+1),contact->email,(w_Phone+1),contact->phone);
        printf("|%-*s | %-*s | %-*s |\n",(w_Name+1),"",(w_EMail+1),"",(w_Phone+1),"");
    }

    // If there are more than one contact to display, execute the following block.
    if (size > 1)
    {
        // Determine the length of the largest string that would be displayed to the user.
        for (int i=0;i<size;i++)
        {
            const unsigned int w_Name_t = strlen((contact+i)->name);
            const unsigned int w_EMail_t = strlen((contact+i)->email);
            const unsigned int w_Phone_t = strlen((contact+i)->phone);

            if (w_Name_t > w_Name)
                w_Name = w_Name_t;

            if (w_EMail_t > w_EMail)
                w_EMail = w_EMail_t;

            if (w_Phone_t > w_Phone)
                w_Phone = w_Phone_t;
        }


        printf("\n");

        // Finally display the particulars in the contact ot the user.
        for (int i=0;i<size;i++)
        {
            printf("%-*s | %-*s | %-*s |",(w_Name+1),(contact+i)->name,(w_EMail+1),(contact+i)->email,(w_Phone+1),(contact+i)->phone);
             printf("\n");
        }
    }
}
