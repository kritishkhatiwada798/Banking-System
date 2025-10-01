#ifndef ACCOUNT_H
#define ACCOUNT_H

#define MAX_PASSWORD 16
#define MAX_NAME 50
#define MAX_EMAIL 50

typedef struct
{
    int number;
    char holderName[MAX_NAME];
    double balance;
    char password[MAX_PASSWORD];
    char holderEmail[MAX_EMAIL];
} Bank;

// Global Variables
extern Bank *Account;
extern int total_accounts;

// Account Functions
void create_account();  
void login();
void homePage(int i);
void view(int i);
void deposit(int i);
void withdraw(int i);
void deleteAccount(int i);

// File Persistence
void saveAccountsToFile();
void loadAccountsFromFile();

#endif
