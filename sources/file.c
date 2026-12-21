#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file.h"
#include "additional.h"
#include "string_labels.h"

// A function to save all the contacts to the file.
int saveContactsToFile(AddressBook *addressBook)
{
    // The path of the file is specified at CONTACT_FILE_PATH.
    FILE *file = fopen(CONTACT_FILE_PATH, "w");

    // If the file pointer is NULL, the file could not be read, so return a 1.
    if (file == NULL)
    {
        return ERROR_CANNOT_WRITE_TO_FILE;
    }

    // Save the number of contacts in the address book after the word 'SIZE='
    fprintf(file, "SIZE=%d\n", addressBook->contactCount);

    // Save the particulars in each contact to the contact file.
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(file, "%s,%s,%s",
                addressBook->contacts[i].name,
                addressBook->contacts[i].email,
                addressBook->contacts[i].phone
        );

        if ((i + 1) != addressBook->contactCount)
            fprintf(file, "\n");
    }

    // Close the file after all operations are complete.
    fclose(file);

    return FILE_READ_SUCCESS;
}

// A function to load all the contacts from the file.
int loadContactsFromFile(AddressBook *addressBook)
{
    // Store the pointer to the contacts file in the pointer variable `file`.
    FILE *file = fopen(CONTACT_FILE_PATH, "r");

    // Each line in the contacts file are stored in this following array.
    char line[200];

    // If the file is not available to be read, return 1.
    if (file == NULL)
    {
        return FILE_READ_FAILED;
    }

    /*
     * a) A particular in the contact is delimited by a comma (',').
     * b) A equals to ('=') is to delimit the 'SIZE' from the value it holds.
     *
     * The above delimiters are required for strtok().
     **/
    char *delim = "=,\n";

    char *token = nullptr; // A pointer to the first letter of the token currently identified.

    int index = 0; // The index is used to mark the current position in the contacts array.


    /*
     *  The following block reads each line from the file, then passes it to the strtok() function. When the strtok()
     *  function returns a non-NULL pointer, a valid token exists and that string identified by the token is copied to
     *  the appropriate variable in the structure.
     */
    while (fgets(line, 200, file))
    {
        //printf("%s", line);
        token = strtok(line, delim);
        int ctr = 0;

        while (token != nullptr)
        {
            if (strcmp(token, "SIZE") == 0)
            {
                token = strtok(nullptr, delim);
                addressBook->contactCount = atoi(token);


                if (addressBook->contactCount < 1)
                    return ERROR_NO_CONTACTS;

                goto exit_without_incrementing_index;;
            }


            /*
             *In any given iteration of this while loop, if :
             * a) ctr = 1, then the current token represents a name.
             * b) ctr = 2, then the current token represents an email.
             * c) ctr = 3, then the current token represents a phone number.
             * However, in an iteration where the SIZE is determined, the following blocks will not be executed.
             *
             */

            if (ctr==0)
            {
                strcpy(addressBook->contacts[index].name, token);
            }

            if (ctr==1)
            {
                strcpy(addressBook->contacts[index].email, token);
            }

            if (ctr==2)
            {
                strcpy(addressBook->contacts[index].phone, token);
            }

            if (ctr>2)
                goto exit_after_incrementing_index;;

            token = strtok(nullptr,delim);
            ++ctr;

        }

    exit_after_incrementing_index:
        ++index;
        exit_without_incrementing_index:
        ;
    }

    fclose(file);

    /*
     * If the contacts file has been read successfully, but the contactCount is set to 0, it means an error has occurred while reading the contacts file.
     * In this case, return ERROR_DETERMINING_CONTACTS
     */
    if (addressBook->contactCount==0) {
        return ERROR_DETERMINING_CONTACTS;
    }

    return FILE_READ_SUCCESS;
}

/*
 * If there was an error opening the contacts file, this function display's the nature of the error. If the error is fatal
 * to the program, this function also stops the program to prevent working with incorrect or invalid data. However, if no
 * error was encountered, this function ends silently.
 */
void showFileErrorMessage(const int code, const int exitonerror)
{
    switch (code)
    {
        case FILE_READ_SUCCESS:
            break;
        case FILE_READ_FAILED:
            printf(ERROR_FILE_UNABLE_TO_READ);
            if (exitonerror)
                exit(1);
            break;
        case ERROR_CANNOT_WRITE_TO_FILE:
            printf(ERROR_FILE_UNABLE_TO_WRITE);
            if (exitonerror)
                exit(1);
            break;
        case ERROR_NO_CONTACTS:
            printf(ADDRESS_BOOK_EMPTY);
            if (exitonerror)
                exit(0);
            break;
        case ERROR_DETERMINING_CONTACTS:
            printf(ERROR_FILE_UNABLE_TO_READ_CONTACTS);
            exit(1);
            break;
        default:
            printf("UNDETERMINED ERROR");
            exit(1);
    }
}
