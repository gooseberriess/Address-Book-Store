#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "contact.h"
#include "additional.h"
#include "string_labels.h"


/*A function to assist in the sorting by name.
If the alphabet (ASCII value) of the name in the current index exceeds the one in the subsequent index, then an 1 is returned.
If the aphabet (ASCII value) of the name in the current index is less than the one in the subseqent index, then -1 is returned.
Otherwise, a 0 is returned.
*/
static int compareByName(const void *a, const void *b)
{
    Contact *contact_a = (Contact *) a;
    Contact *contact_b = (Contact *) b;


    if (contact_a->name[0] > contact_b->name[0]) return +1;
    if (contact_a->name[0] < contact_b->name[0]) return -1;
    if (contact_a->name[0] == contact_b->name[0]) return 0;

    if (contact_a->phone[0] > contact_b->phone[0]) return +1;
    if (contact_a->phone[0] < contact_b->phone[0]) return -1;
    if (contact_a->phone[0] == contact_b->phone[0]) return 0;

    return 1;
}

/*A function to assist in the sorting by email.
If the alphabet (ASCII value) of the email in the current index exceeds the one in the subsequent index, then an 1 is returned.
If the alphabet (ASCII value) of the email in the current index is less than the one in the subseqent index, then -1 is returned.
Otherwise, a 0 is returned.
*/

static int compareByEMail(const void *a, const void *b)
{
    Contact *contact_a = (Contact *) a;
    Contact *contact_b = (Contact *) b;

    if (contact_a->email[0] > contact_b->email[0]) return +1;
    if (contact_a->email[0] < contact_b->email[0]) return -1;
    if (contact_a->email[0] == contact_b->email[0]) return 0;

    return 1;
}

/*A function to assist in the sorting by name.
If the alphabet (ASCII value) of the phone in the current index exceeds the one in the subsequent index, then an 1 is returned.
If the aphabet (ASCII value) of the phone in the current index is less than the one in the subseqent index, then -1 is returned.
Otherwise, a 0 is returned.
*/
static int compareByPhone(const void *a, const void *b)
{
    Contact *contact_a = (Contact *) a;
    Contact *contact_b = (Contact *) b;


    if (contact_a->phone[0] > contact_b->phone[0]) return +1;
    if (contact_a->phone[0] < contact_b->phone[0]) return -1;
    if (contact_a->phone[0] == contact_b->phone[0]) return 0;

    return 1;
}


/*
 * This function will list all the contacts in the address book using a user selected criteria.
 * *addressbook is a pointer to a variable of type AddressBook and sortCriteria is a code that determines
 * which sorting method must be adopted.
 *
 * If the Address Book is empty, it will not continue any further and return with a message.
 **/
void listContacts(const AddressBook *addressBook, const int sortCriteria)
{
    AddressBook addressBook_cpy;
    memcpy(&addressBook_cpy, addressBook, sizeof(AddressBook));
    if (isAddressBookEmpty(&addressBook_cpy))
    {
        showMessage(ADDRESS_BOOK_EMPTY);
        return;
    }

    showHeader("LIST ALL CONTACTS");
    switch (sortCriteria)
    {
        case 1:
            showSubHeader("List sorted by name",'-',0);
            qsort(addressBook_cpy.contacts, addressBook_cpy.contactCount, sizeof(addressBook_cpy.contacts[0]),
                  compareByName);
            break;

        case 2:
            showSubHeader("List sorted by E-Mail",'-',0);
            qsort(addressBook_cpy.contacts, addressBook_cpy.contactCount, sizeof(addressBook_cpy.contacts[0]),
                  compareByEMail);
            break;

        case 3:
            showSubHeader("List sorted by Phone",'-',0);
            qsort(addressBook_cpy.contacts, addressBook_cpy.contactCount, sizeof(addressBook_cpy.contacts[0]),
                  compareByPhone);
            break;
        default:
            ;
    }

    displayContacts(addressBook_cpy.contacts,addressBook->contactCount);
}


/*
 * This function is used to create a contact in the Address Book. The function requires a pointer to
 * a variable of type AddressBook. Multiple contacts with the same name is allowed, however no two contacts
 * can have the same phone number or email id.
 *
 * If the user provides a phone number or email id that is already part of the Address Book, the user will be informed
 * of the restriction and will be prompted again for a different phone number or email.
 */
void createContact(AddressBook *addressBook)
{
    char name[50], phone[20], email[50];

    showHeader("CREATE CONTACT");
    printf("\n\n");
    getString("Enter a name for the contact", name);

    ask_number:
    getNumber("Enter a phone number for the contact", phone);
    if (isPhoneAlreadyUsed(addressBook,phone))
    {
        goto ask_number;
    }

    ask_email:
    getString("Enter the email address of the contact", email);
    if (validateEmail(email) == 0)
    {
        showMessage(ERROR_EMAIL);
        goto ask_email;
    }

    if (isEMailAlreadyUsed(addressBook,email))
    {
        goto ask_email;
    }

    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);
    ++addressBook->contactCount;
}

/*
 * This function is used to search the Address Book for a particular contact. The function takes a pointer to
 * a variable of type AddressBook. If this function is invoked, the user will be prompted a list of options which allows
 * the user to search by name, a phone number or an email id. In case the user chooses to search a contact by name
 * and a name is associated with multiple contacts, the user will need to provide additional details such as a phone
 * number or email.
 *
 * If the Address Book happens to be empty, this function will not continue any further and will return with a message to the user.
 */
void searchContact(const AddressBook *addressBook)
{
    if (isAddressBookEmpty(addressBook))
    {
        showMessage(ADDRESS_BOOK_EMPTY);
        return;
    }

    showHeader("SEARCH CONTACTS");
    showSubHeader("Select an option below : ",'-',1);
    showMessage("1. Search by Name");
    showMessage("2. Search by Phone number");
    showMessage("3. Search by Email");

    select_choice:
    switch (get_choice())
    {
        case 1:
            searchContactByName(addressBook);
            break;
        case 2:
            searchContactByPhone(addressBook);
            break;
        case 3:
            searchContactByEMail(addressBook);
            break;

        default:
            showMessage(INVALID_OPTION);
            goto select_choice;

    }
}

/*
 * This function allows a user to modify the particulars of an existing contact. The function takes a pointer to a variable of type
 * AddressBook. The function if invoked will list out options that allow the user to search a contact by name, phone number or email
 * and modify them. If two or more contacts bear the same name, the user is prompted to provide additional details such a phone number or
 * email.
 *
 * The function stop and return if the AddressBook is empty at the outset.
 **/
void editContact(AddressBook *addressBook)
{
    if (isAddressBookEmpty(addressBook))
    {
        showMessage(ADDRESS_BOOK_EMPTY);
        return;
    }

    showHeader("SEARCH CONTACTS");
    showSubHeader("Select an option below : ",'-',1);
    showMessage("1. Search by Name and Edit");
    showMessage("2. Search by Phone Number and Edit");
    showMessage("3. Search by E-Mail and Edit");

    select_choice:
    switch (get_choice())
    {
        case 1:
            editContactByName(addressBook);
            break;
        case 2:
            editContactByPhone(addressBook);
            break;
        case 3:
            editContactByEMail(addressBook);
            break;

        default:
            showMessage(INVALID_OPTION);
            goto select_choice;

    }
}

/*
 * This function allows a user to delete a contact. The function takes a pointer to a variable of type
 * AddressBook. The function if invoked will list out options that allow the user to search a contact by name, phone number or email
 * and delete them. If two or more contacts bear the same name, the user is prompted to provide additional details such a phone number or
 * email.
 *
 * The function stop and return if the AddressBook is empty at the outset.
 **/
void deleteContact(AddressBook *addressBook)
{
    if (isAddressBookEmpty(addressBook))
    {
        showMessage(ADDRESS_BOOK_EMPTY);
        return;
    }

    showHeader("DELETE A CONTACT");
    showSubHeader("Select an option below : ",'-',1);
    showMessage("1. Search by Name and delete");
    showMessage("2. Search by Phone Number and delete");
    showMessage("3. Search by E-Mail and delete");

    select_choice:
    switch (get_choice())
    {
        case 1:
            deleteContactByName(addressBook);
            break;
        case 2:
            deleteContactByPhone(addressBook);
            break;
        case 3:
            deleteContactByEMail(addressBook);
            break;

        default:
            showMessage(INVALID_OPTION);
            goto select_choice;

    }
}
