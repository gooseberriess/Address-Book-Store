#ifndef ADDITIONAL_H
#define ADDITIONAL_H

void getString(const char *,char []);
void getNumber(const char *,char []);
void showMessage(const char *);
void showHeader(const char*);
void showSubHeader(const char*,char,int);

int validateEmail(char *);
int isValidContactNumber(char *);
void showInfo(int n,...);
void delete_spaces(char *);
void delete_all_spaces(char *);
int get_choice();
long convertToNum(char *);

int compare(const void *, const void*);

#endif