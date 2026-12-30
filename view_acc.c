
#include "banking.h"

void viewAccount(void)
{
    long long accountNumber;
    int pin;

    struct Customer *customer;

    printf("\n========== VIEW ACCOUNT DETAILS ==========\n");

    printf("Enter Account Number: ");
    scanf("%lld", &accountNumber);

    printf("Enter PIN: ");
    scanf("%d", &pin);

    //find customer account 
    customer = findAccount(accountNumber);

    if (customer == NULL)
    {
        printf("\nAccount Not Found!\n");
        return;
    }

    //verify pin
    if (customer->pin != pin)
    {
        printf("\nIncorrect PIN!\n");
        return;
    }

    //display account details 
    printf("\n========== ACCOUNT DETAILS ==========\n");

    printf("Customer Name : %s\n", customer->name);

    printf("Address       : %s\n", customer->address);

    printf("Contact       : %s\n", customer->phone);

    printf("Email         : %s\n", customer->email);

    printf("Date of Birth : %s\n", customer->dob);

    printf("Account Number: %lld\n", customer->accountNumber);

    printf("Account Type  : %s\n", customer->accountType);

    printf("Balance       : Rs. %.2lf\n", customer->balance);

    printf("=====================================\n");
}

