
#include "banking.h"

void updateAccount(void)
{
    long long accountNumber;
    int pin;
    int choice;

    struct Customer *customer;

    printf("\n========== UPDATE ACCOUNT DETAILS ==========\n");

    printf("Enter Account Number: ");
    scanf("%lld", &accountNumber);

    printf("Enter PIN: ");
    scanf("%d", &pin);

    /* Find customer account */
    customer = findAccount(accountNumber);

    if (customer == NULL)
    {
        printf("\nAccount not found!\n");
        return;
    }

    /* Verify PIN */
    if (customer->pin != pin)
    {
        printf("\nIncorrect PIN!\n");
        return;
    }

    printf("\nAccount Verified Successfully!\n");

    while (1)
    {
        printf("\n========== UPDATE MENU ==========\n");
        printf("1. Update Name\n");
        printf("2. Update Address\n");
        printf("3. Update Contact Number\n");
        printf("4. Update Email\n");
        printf("5. Update Date of Birth\n");
        printf("6. Update Account Type\n");
        printf("7. Back to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter New Name: ");
                scanf(" %49[^\n]", customer->name);

                printf("\nName Updated Successfully!\n");
                break;

            case 2:
                printf("Enter New Address: ");
                scanf(" %99[^\n]", customer->address);

                printf("\nAddress Updated Successfully!\n");
                break;

            case 3:
                printf("Enter New Contact Number: ");
                scanf(" %14s", customer->phone);

                printf("\nContact Number Updated Successfully!\n");
                break;

            case 4:
                printf("Enter New Email: ");
                scanf(" %49s", customer->email);

                printf("\nEmail Updated Successfully!\n");
                break;

            case 5:
                printf("Enter New Date of Birth: ");
                scanf(" %14s", customer->dob);

                printf("\nDate of Birth Updated Successfully!\n");
                break;

            case 6:
                printf("\nSelect New Account Type:\n");
                printf("1. Savings\n");
                printf("2. Current\n");
                printf("Enter choice: ");

                int typeChoice;
                scanf("%d", &typeChoice);

                if (typeChoice == 1)
                {
                    strcpy(customer->accountType, "Savings");
                    printf("\nAccount Type Updated to Savings!\n");
                }
                else if (typeChoice == 2)
                {
                    strcpy(customer->accountType, "Current");
                    printf("\nAccount Type Updated to Current!\n");
                }
                else
                {
                    printf("\nInvalid Account Type!\n");
                }

                break;

            case 7:
                printf("\nReturning to Main Menu...\n");
                return;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }
    }
}

