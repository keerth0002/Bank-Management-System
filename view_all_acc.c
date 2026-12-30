
#include "banking.h"

void viewAllAccounts(void)
{
    int i;

    printf("\n========================================\n");
    printf("       ALL CUSTOMER ACCOUNT DETAILS\n");
    printf("========================================\n");

    if (accountCount == 0)
    {
        printf("\nNo Customer Accounts Available!\n");
        return;
    }

    for (i = 0; i < accountCount; i++)
    {
        printf("\n----------------------------------------\n");
        printf("          CUSTOMER %d DETAILS\n", i + 1);
        printf("----------------------------------------\n");

        printf("Account Number : %lld\n",
               customers[i].accountNumber);

        printf("Customer Name  : %s\n",
               customers[i].name);

        printf("Address        : %s\n",
               customers[i].address);

        printf("Contact Number : %s\n",
               customers[i].phone);

        printf("Email Address  : %s\n",
               customers[i].email);

        printf("Date of Birth  : %s\n",
               customers[i].dob);

        printf("Account Type   : %s\n",
               customers[i].accountType);

        printf("Balance        : Rs. %.2lf\n",
               customers[i].balance);
    }

    printf("\n========================================\n");
    printf("Total Accounts: %d\n", accountCount);
    printf("========================================\n");
}

