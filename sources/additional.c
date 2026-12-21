#include<stdio.h>
#include<stdio_ext.h>
#include<string.h>
#include <ctype.h>

#include "additional.h"
#include "string_labels.h"

// Checks if a character is a space or a tab.
static int is_space(char c,int only_check_tabs)
{
    if (c=='\t')return 1;
    if (c==' ' && only_check_tabs==0)return 1;

    return 0;
}

// If a string is empty, this function returns 1 else it returns a 0.
static int is_empty(char *str)
{
    if (str==nullptr)
    {
        return 1;
    }

    if (str[0]=='\0')
    {
        return 1;
    }

    for (int i=0;str[i]!='\0';i++)
    {
        if (!is_space(str[i],0))
            return 0;
    }

    return 1;
}

// This function is used to get a some string value from the user.
void getString(const char *label,char data[])
{
    ask_string:
    memset(data,'\0',sizeof(data));
    printf("%s : ",label);
    __fpurge(stdin);
    scanf("%[^\n]",data);
    if (is_empty(data))
    {
        showMessage(EMPTY_INPUT);
        goto ask_string;
    }
    delete_spaces(data);
    __fpurge(stdin);
}

// This function is used get a phone number from the user. A validation to ascertain the correctness of a phone number is performed here.
void getNumber(const char *label,char number[])
{
    ask_number:
    memset(number,'\0',sizeof(number));
    printf("%s : ",label);
    __fpurge(stdin);
    scanf("%[^\n]",number);

    // for (int i=0;number[i]!='\0';i++)
    // {
    //     if (!isdigit(number[i]))
    //     {
    //         showMessage(INVALID_NUMBER);
    //         goto ask_number;
    //     }
    // }

    switch (isValidContactNumber(number)) {
        case 2:
            showMessage(ERROR_INVALID_PHONE_NUMBER);
            goto ask_number;
        case 3:
            showMessage(ERROR_PHONE_UNDER_10);
            goto ask_number;
        default:
            ;
    }

    if (is_empty(number))
    {
        showMessage(EMPTY_INPUT);
        goto ask_number;
    }
    delete_all_spaces(number);
    __fpurge(stdin);
}

/*This function used to get a choice from the user. If the choice cannot converted to a value greater than 0 then it
 *returns -1.
 *
 */
int get_choice()
{
    char choice[200];
    int choice_num = 0;
    printf("\nEnter the option number from the menu : ");
    __fpurge(stdin);
    scanf("%[^\n]",choice);
    __fpurge(stdin);

    if (choice[0]=='-')
        return -1;

    choice_num = convertToNum(choice);

    if (choice_num==0)
        return -1;
    else
        return choice_num;
}

// A function to show a message to the user.
void showMessage(const char *message)
{
    printf("\n%s\n",message);
}

// This function displays a header. Regardless of the case of the label, the output is always uppercase.
void showHeader(const char *label)
{
    for (unsigned long i=0;label[i]!='\0';i++)printf("++");

    printf("\n");
    for (unsigned long i=0;label[i]!='\0';i++)
    {
        printf("%c",toupper(label[i]));
    }
    printf("\n");

    for (unsigned long i=0;label[i]!='\0';i++)printf("++");
}

/* This function is used to display sub headers. Except when display_as_is is set, the header is always displayed in
 * uppercase regardless of the case of the label.
 * */
void showSubHeader(const char *label,const char pattern,const int display_as_is)
{
    printf("\n\n");

    for (unsigned long i=0;label[i]!='\0';i++)
    {
        if (!display_as_is)
        {
            if (i==0)
                printf("%c",toupper(label[i]));
            else
                printf("%c",tolower(label[i]));
        }
        else
        {
            printf("%c",label[i]);
        }
    }

    printf("\n");

    for (unsigned long i=0;label[i]!='\0';i++)printf("%c",pattern);

    printf("\n");
}

// A function to ascertain the correctness of an email address.
int validateEmail(char *email)
{
    int at = 0;

    for (unsigned int i=0;i<strlen(email);i++)
    {
        if (email[i]=='@')
            ++at;
    }

    if (at==0) return 0; // If there is no @, return 0;

    int index_of_dot = -1;

    for (unsigned int i=0;i<strlen(email);i++)
    {
        if (email[i]=='.')
            index_of_dot = i;
    }

    if (index_of_dot==-1) return 0; // If there is no dot, return 0.

    if (index_of_dot == ((int)strlen(email))-1) return 0; // If dot is the last character, return 0.

    if (isalpha(email[index_of_dot+1]) && isalpha(email[index_of_dot+2]))
    {
        return 1;
    }

    return 0;
}

// A function to acertain the correctness of a phone number. The function returns a
// 1 if no error is
int isValidContactNumber(char *number)
{
    int i = 0;
    for (;number[i]!='\0';i++)
    {
        if (!isdigit(number[i]))
            return 2;

    }

    if (i<10)
        return 3;

    return 1;
}


// A function to trim off spurious spaces from the input.
void delete_spaces(char *str)
{
    unsigned int rd_ctr= 0;
    unsigned int wr_ctr = 0;

    int first_word_encountered = 0;
    while (str[rd_ctr]!='\0')
    {
        // This block removes all spaces and tabs in the beginning of the sentence.
        if (is_space(str[rd_ctr],0) && first_word_encountered==0)
        {
            ++rd_ctr;
            continue;
        }

        first_word_encountered = 1;

        // This block of the code removes spaces and tabs between words.
        if (is_space(str[rd_ctr],0))
        {
            if (is_space(str[rd_ctr+1],0))
            {
                ++rd_ctr;
                continue;
            }
        }

        str[wr_ctr] = str[rd_ctr];
        ++wr_ctr;
        ++rd_ctr;
    }

    str[wr_ctr] = '\0';

    for (int i=0;str[i]!='\0';i++)
    {
        if (is_space(str[i],1))
            str[i]=' ';
    }
}

// This function deletes all spaces from the input.
void delete_all_spaces(char *str)
{
    unsigned int rd_ctr = 0;
    unsigned int wr_ctr = 0;

    while (str[rd_ctr]!='\0')
    {
        if (is_space(str[rd_ctr],0))
        {
            ++rd_ctr;
            continue;
        }

        str[wr_ctr] = str[rd_ctr];
        ++wr_ctr;
        ++rd_ctr;
    }

    str[wr_ctr] = '\0';
}

// This function converts a number in character form to integer form.
static int char_to_num(char num)
{
    // If the entered charcter is a number, the difference num and 48 results in the actual integer that the charcter represents.
    // Otherwise, it will be a different number.
    int retNum = num-48;

    // Check if the difference calculated above is between 0-9. If not return a -1.
    if (retNum<0 || retNum>9)
        return -1;

    // If the difference calculated earlier is a number between 0-9, then return that.
    return retNum;
}

long convertToNum(char *strnum)
{
    unsigned long len = strlen(strnum); // The length of the numeric string.
    int stop = 1;
    // Indicates the sign of the number. If it is positive 1, the result is positive. If its is a negative 1, the result is negative.
    int sign = 1;

    // The number that will be returned.
    long num = -1;

    // A counter for the loop.
    unsigned long i = 0;

    switch (strnum[0])
    {
        case '+':
            sign = 1;
            i = 1;
            break;

        case '-':
            sign = -1;
            i = 1;
            break;

        default:
            sign = 1;
            i = 0;
            break;
    }

    for (;i<len;i++)
    {
        // Try to convert the current charcter to a number.
        int tmp = char_to_num(strnum[i]);

        if (tmp==-1 && stop == 1)
        {
            return 0;
        }

        if (tmp!=-1)
        {
            stop = 0;

            if (num==-1)
                num = tmp;
            else
                num = num*10 + tmp;

        }
    }

    // Return the number (with the appropriate sign).
    return sign*num;
}

