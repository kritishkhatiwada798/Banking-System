#include <stdio.h>
#include <stdlib.h>
#include "account.h"
#include "utils.h"

int main()
{
    Account = NULL;
    total_accounts = 0;

    loadAccountsFromFile(); // Load accounts at startup
    displayBankName();

    char choice;
    while (1)
    {
        pageLooks_1();
        printf("\t\t>CREATE ACCOUNT - 1 \t||\tLOGIN - 2 \t||\tEXIT - 0<\n\n");
        printf("Press[1-2-0]: ");
        choice = getchar();
        clearInputBuffer();

        switch (choice)
        {
        case '1':
            create_account();
            break;
        case '2':
            login();
            break;
        case '0':
            free(Account);
            clearScreen();
            printf("\n--------------------- \n");
            printf("|EXITED SUCCESSFULLY| \n");
            printf("--------------------- \n");
            return 0;
        default:
            clearScreen();
            printf(" \n>>[Error: Invalid Button Pressed]<< \n\n");
            break;
        }
    }

    return 0;
}
