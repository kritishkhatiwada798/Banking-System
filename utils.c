#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "account.h"
#include "utils.h"

extern Bank *Account;
extern int total_accounts;

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    displayBankName();
}

void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void displayBankName()
{
    printf("\t\t\t============================================\n");
    printf("\t\t\t|>|             THE EMPTY VAULT            |<|\n");
    printf("\t\t\t============================================\n\n");
}

void pageLooks_1()
{
    printf("\n----------------------------------------------------------------------------------------------------------------------\n");
}

// Generates a unique 4-digit account number
int generateUniqueAccountNumber()
{
    int unique, accNum;
    srand((unsigned int)time(NULL));
    do
    {
        unique = 1;
        accNum = (rand() % 9000) + 1000;
        for (int j = 0; j < total_accounts; j++)
        {
            if (Account[j].number == accNum)
            {
                unique = 0;
                break;
            }
        }
    } while (!unique);
    return accNum;
}
