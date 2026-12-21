#ifndef FILE_H
#define FILE_H

#define FILE_READ_SUCCESS 0
#define FILE_READ_FAILED 1
#define ERROR_DETERMINING_CONTACTS 2
#define ERROR_NO_CONTACTS 3
#define ERROR_CANNOT_WRITE_TO_FILE 4


#include "contact.h"

int saveContactsToFile(AddressBook *addressBook);
int loadContactsFromFile(AddressBook *addressBook);
void showFileErrorMessage(int code,int exitonerror);

#endif
