
#include <stdio.h>
#include "banking.h"

int main()
{
    int choice;

    // Load existing customer records
    loadData();

    while (1)
    {
        printf("\n====================================\n");
        printf("       BANK MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Create Account\n");
        printf("2. Update Account Details\n");
        printf("3. Delete Account\n");
        printf("4. View Account Details\n");
        printf("5. Deposit Money\n");
        printf("6. Withdraw Money\n");
        printf("7. View All Accounts\n");
        printf("8. Transaction History\n");
        printf("9. Save and Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch (choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                updateAccount();
                break;

            case 3:
                deleteAccount();
                break;

            case 4:
                viewAccount();
                break;

            case 5:
                depositMoney();
                break;

            case 6:
                withdrawMoney();
                break;

            case 7:
                viewAllAccounts();
                break;

            case 8:
                transactionHistory();
                break;

            case 9:
                saveData();
                printf("\nData saved successfully!\n");
                printf("Thank you for using Bank Management System.\n");
                return 0;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}

