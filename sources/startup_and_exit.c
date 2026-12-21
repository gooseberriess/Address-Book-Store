#include<stdio.h>
#include<stdlib.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "additional.h"
#include "string_labels.h"

/*
 * A function to initialize the program with values from the contacts file. If the contacts file is not found in the path
 * specified at CONTACT_FILE_PATH, the program is loaded with default values which the user could edit or delete.
 */
void initialize(AddressBook *addressBook)
{
    int errorcode = 0;
    addressBook->contactCount = 0;
    //Load contacts from file during initialization (After files)
    if ((errorcode = loadContactsFromFile(addressBook)))
    {
        // If no contact file is found empty, simply return (will goto main menu).
        if (errorcode == ERROR_NO_CONTACTS) {
            return;
        }

        // If no contact file is available at the expected path which is CONTACT_FILE_PATH, inform this fact to the user and let default values be loaded.
        if (errorcode == FILE_READ_FAILED) {
            if (DBG)
            printf(INFO_NO_CONTACTS_FILE,CONTACT_FILE_PATH);
        }

        // If there is a contact file at the expected path but it cannot be read, then inform the user of the error and exit the application.
        if (errorcode == ERROR_DETERMINING_CONTACTS) {
            showFileErrorMessage(errorcode, 1);
        }

        // The following statement allows the application to load with default values if no contact file is found in the expected path.
        populateAddressBook(addressBook);

        // As soon as the default values are populated, save the values to the disk.
        showFileErrorMessage(saveContactsToFile(addressBook),1);
    }
}

/*
 * This function must be called before the program exits properly. Before the program stops, all contact information in the memory
 * is transferred to the file on the disk.
 */
void saveAndExit(AddressBook *addressBook)
{
    showFileErrorMessage(saveContactsToFile(addressBook),1); // Save contacts to file
}