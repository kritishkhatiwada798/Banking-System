#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "account.h"
#include "utils.h"

#define FILE_NAME "TEV.dat"

Bank *Account = NULL;
int total_accounts = 0;

// Load accounts from file at startup
void loadAccountsFromFile()
{
    FILE *file = fopen(FILE_NAME, "rb");
    if (!file)
        return; // File doesn't exist yet

    Bank temp;
    while (fread(&temp, sizeof(Bank), 1, file) == 1)
    {
        Account = realloc(Account, (total_accounts + 1) * sizeof(Bank));
        if (!Account)
        {
            printf("Memory allocation failed while loading accounts.\n");
            fclose(file);
            return;
        }
        Account[total_accounts] = temp;
        total_accounts++;
    }

    fclose(file);
}

// Save accounts to file
void saveAccountsToFile()
{
    FILE *file = fopen(FILE_NAME, "wb");
    if (!file)
    {
        printf("Failed to open file for saving accounts.\n");
        return;
    }

    for (int i = 0; i < total_accounts; i++)
    {
        fwrite(&Account[i], sizeof(Bank), 1, file);
    }

    fclose(file);
}

// Create new account
void create_account()
{
    Bank *acc;
    Account = realloc(Account, (total_accounts + 1) * sizeof(Bank));
    if (!Account)
    {
        clearScreen();
        printf(" \n>>[Error: Memory allocation failed!]<<\n\n");
        return;
    }
    acc = &Account[total_accounts];

    clearScreen();
    printf("|--|CREATE ACCOUNT|--|\n");
    pageLooks_1();

    // NAME
    printf("Enter Name: ");
    fgets(acc->holderName, MAX_NAME, stdin);
    acc->holderName[strcspn(acc->holderName, "\n")] = 0;

    // Email
    while (1)
    {
        printf("Enter Email: ");
        fgets(acc->holderEmail, MAX_EMAIL, stdin);
        acc->holderEmail[strcspn(acc->holderEmail, "\n")] = 0;
        if (strchr(acc->holderEmail, '@') == NULL || strchr(acc->holderEmail, '.') == NULL)
        {
            printf("\n>[Error: Invalid Email Format!]< \n->");
        }
        else
            break;
    }

    // PASSWORD
    while (1)
    {
        printf("Make Password [0-15] characters: ");
        fgets(acc->password, MAX_PASSWORD, stdin);
        acc->password[strcspn(acc->password, "\n")] = 0;
        if (strlen(acc->password) > 15)
        {
            printf("\n>[Error: Password Format Not Met!]< \n->");
        }
        else
            break;
    }

    acc->number = generateUniqueAccountNumber();
    acc->balance = 0.0;

    total_accounts++;
    saveAccountsToFile();

    clearScreen();
    printf("\t|Account Created| \n");
    printf("ACCOUNT NUMBER: %d\n\n", acc->number);
}

// Login function
void login()
{
    if (total_accounts == 0)
    {
        clearScreen();
        printf("\n>>[Error: Create Account To Login]<< \n\n");
        return;
    }

    int account_number, found = 0;
    char password[MAX_PASSWORD];

    clearScreen();
    printf("|--|LOGIN PAGE|--|\n");
    pageLooks_1();

    printf("Enter Your Account Number: ");
    scanf("%d", &account_number);
    clearInputBuffer();

    printf("Enter Your Password: ");
    fgets(password, MAX_PASSWORD, stdin);
    password[strcspn(password, "\n")] = 0;

    for (int i = 0; i < total_accounts; i++)
    {
        if (Account[i].number == account_number && strcmp(Account[i].password, password) == 0)
        {
            found = 1;
            clearScreen();
            printf(">|LOGIN SUCCESSFUL|< \n");
            pageLooks_1();
            printf("Press any key to continue: ");
            getchar();
            homePage(i);
            break;
        }
    }

    if (!found)
    {
        clearScreen();
        printf("|--|LOGIN PAGE|--|\n>[LOGIN FAILED: Incorrect Account Number or Password]< \n");
    }
}

// Home Page
void homePage(int i)
{
    char choice;
    while (1)
    {
        clearScreen();
        printf("|--|HOME PAGE|--|\n");
        pageLooks_1();
        
        printf("\nWELCOME, %s\n\n", Account[i].holderName);
        printf("\t\t>VIEW ACCOUNT DETAILS - 1 \t||\tDEPOSIT - 2 \t||\tWITHDRAW - 3 \t||\tDELETE ACCOUNT - 4 \t||\tBACK - 0<\n\n");
        printf("Press[1-2-3-4-0]: ");
        choice = getchar();
        clearInputBuffer();

        switch (choice)
        {
        case '1':
            view(i);
            break;
        case '2':
            deposit(i);
            break;
        case '3':
            withdraw(i);
            break;
        case '4':
            deleteAccount(i);
            return; // exit after deletion
        case '0':
            return;
        default:
            clearScreen();
            printf(" \n>>[Error: Invalid Button Pressed]<< \n\n");
            break;
        }
    }
}

// View Account Details
void view(int i)
{
    clearScreen();
    printf("|--|ACCOUNT DETAILS|--|\n");
    pageLooks_1();

    printf("ACCOUNT NUMBER: %d\n", Account[i].number);
    printf("ACCOUNT HOLDER: %s\n", Account[i].holderName);
    printf("ACCOUNT HOLDER EMAIL: %s\n", Account[i].holderEmail);
    printf("ACCOUNT BALANCE: Rs. %.2lf\n", Account[i].balance);

    pageLooks_1();
    printf("\nPress any key to go back: ");
    getchar();
}

// Deposit
void deposit(int i)
{
    double depo_money;

    clearScreen();
    printf("|--|DEPOSIT MONEY|--|\n");
    printf("ACCOUNT NUMBER: %d\n\n", Account[i].number);
    pageLooks_1();

    printf("Enter Money To Deposit: ");
    if (scanf("%lf", &depo_money) != 1 || depo_money <= 0)
    {
        clearInputBuffer();
        clearScreen();
        printf(">[Error: Invalid Deposit Amount]< \n");
        return;
    }
    clearInputBuffer();

    Account[i].balance += depo_money;
    saveAccountsToFile();

    clearScreen();
    printf(">|DEPOSIT SUCCESSFUL|< \n");
    printf("ACCOUNT NUMBER: %d\n", Account[i].number);
    printf("ACCOUNT BALANCE: Rs. %.2lf\n\n", Account[i].balance);
    pageLooks_1();
    printf("Press any key to back: ");
    getchar();
}

// Withdraw
void withdraw(int i)
{
    double widraw_money;

    clearScreen();
    printf("|--|WITHDRAW MONEY|--|\n");
    printf("ACCOUNT NUMBER: %d\n", Account[i].number);
    printf("ACCOUNT BALANCE: Rs. %.2lf\n\n", Account[i].balance);
    pageLooks_1();

    printf("Enter Money To Withdraw: ");
    if (scanf("%lf", &widraw_money) != 1 || widraw_money <= 0)
    {
        clearInputBuffer();
        clearScreen();
        printf(">[Error: Invalid Withdrawal Amount]< \n");
        return;
    }
    clearInputBuffer();

    if (widraw_money <= Account[i].balance)
    {
        Account[i].balance -= widraw_money;
        saveAccountsToFile();

        clearScreen();
        printf(">|WITHDRAWAL SUCCESSFUL|< \n");
        printf("ACCOUNT NUMBER: %d\n", Account[i].number);
        printf("ACCOUNT BALANCE: Rs. %.2lf\n\n", Account[i].balance);
        pageLooks_1();
        printf("Press any key to back: ");
        getchar();
    }
    else
    {
        clearScreen();
        printf(">[Error: Insufficient Funds]< \n");
    }
}

// Delete Account
void deleteAccount(int i)
{
    if (i < 0 || i >= total_accounts)
        return;

    // Confirm deletion
    char confirm;
    printf("\nAre you sure you want to delete this account? (y/n): ");
    confirm = getchar();
    clearInputBuffer();
    if (confirm != 'y' && confirm != 'Y')
        return;

    for (int j = i; j < total_accounts - 1; j++)
    {
        Account[j] = Account[j + 1];
    }

    total_accounts--;
    if (total_accounts > 0)
        Account = realloc(Account, total_accounts * sizeof(Bank));
    else
    {
        free(Account);
        Account = NULL;
    }

    saveAccountsToFile();
    clearScreen();
    printf(">|ACCOUNT DELETED SUCCESSFULLY|<\n");
    pageLooks_1();
    printf("Press any key to continue: ");
    getchar();
}
