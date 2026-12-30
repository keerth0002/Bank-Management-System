
#include "banking.h"

void withdrawMoney(void)
{
    long long accountNumber;
    int pin;
    double amount;

    struct Customer *customer;

    printf("\n========== WITHDRAW MONEY ==========\n");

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

    //vrify pIN
    if (customer->pin != pin)
    {
        printf("\nIncorrect PIN!\n");
        return;
    }

    printf("\nAccount Verified Successfully!\n");

    printf("Enter Withdrawal Amount: Rs. ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("\nInvalid Withdrawal Amount!\n");
        return;
    }

    //check available balance 
    if (amount > customer->balance)
    {
        printf("\nInsufficient funds available.\n");
        return;
    }

    //update account balance 
    customer->balance -= amount;

    //add transaction to linked list 
    addTransaction(customer, "Withdrawal", amount);

    printf("\nAmount Withdrawn Successfully!\n");

    printf("Withdrawn Amount : Rs. %.2lf\n", amount);
    printf("Remaining Balance: Rs. %.2lf\n", customer->balance);
}

