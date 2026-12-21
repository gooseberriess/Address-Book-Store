#ifndef CONTACT_H
#define CONTACT_H
#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(const AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(const AddressBook *addressBook, int sortCriteria);
void initialize(AddressBook *addressBook);
//void saveContactsToFile(AddressBook *AddressBook);

void searchContactByName(const AddressBook *addressBook);
void searchContactByPhone(const AddressBook *addressBook);
void searchContactByEMail(const AddressBook *addressBook);

void editContactByName(AddressBook *addressBook);
void editContactByPhone(AddressBook *addressBook);
void editContactByEMail(AddressBook *addressBook);
void editContactDetails(Contact *contact);

void deleteContactByName(AddressBook *addressBook);
void deleteContactByPhone(AddressBook *addressBook);
void deleteContactByEMail(AddressBook *addressBook);
void deleteContactDetails(AddressBook *addressBook,Contact contact,int type);

int isPhoneAlreadyUsed(const AddressBook *addressBook,const char *phone);
int isEMailAlreadyUsed(const AddressBook *addressBook,const char *email);


int isAddressBookEmpty(const AddressBook *addressBook);
void displayContacts(const Contact *contacts,int size);

#endif