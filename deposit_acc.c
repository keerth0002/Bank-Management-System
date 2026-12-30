
#include "banking.h"

void depositMoney(void)
{
    long long accountNumber;
    int pin;
    double amount;

    struct Customer *customer;

    printf("\n========== DEPOSIT MONEY ==========\n");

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

    printf("\nAccount Verified Successfully!\n");

    printf("Enter Deposit Amount: Rs. ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("\nInvalid Deposit Amount!\n");
        return;
    }

    //update account balance 
    customer->balance += amount;

    //add transaction to linked list
    addTransaction(customer, "Deposit", amount);

    printf("\nAmount Deposited Successfully!\n");

    printf("Deposited Amount : Rs. %.2lf\n", amount);
    printf("Current Balance  : Rs. %.2lf\n", customer->balance);
}

