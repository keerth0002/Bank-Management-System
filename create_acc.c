
#include "banking.h"

//global-var
struct Customer customers[MAX_ACCOUNTS];
int accountCount = 0;
int nextTransactionID = 1;

//generate a unique 16-digit account number 
long long generateAccountNumber(void)
{
    long long accountNumber;

    do
    {
        accountNumber = 1000000000000000LL +
                        (long long)rand() * rand();

    } while (findAccount(accountNumber) != NULL);

    return accountNumber;
}

//generate a 4-digit pin
int generatePIN(void)
{
    return 1000 + rand() % 9000;
}

//create a new customer account 
void createAccount(void)
{
    struct Customer *customer;
    double initialDeposit;

    if (accountCount >= MAX_ACCOUNTS)
    {
        printf("\nAccount limit reached!\n");
        return;
    }

    customer = &customers[accountCount];

    printf("\n========== CREATE ACCOUNT ==========\n");

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", customer->name);

    printf("Enter Address: ");
    scanf(" %99[^\n]", customer->address);

    printf("Enter Contact Number: ");
    scanf(" %14s", customer->phone);

    printf("Enter Email: ");
    scanf(" %49s", customer->email);

    printf("Enter Date of Birth (DD-MM-YYYY): ");
    scanf(" %14s", customer->dob);

    printf("\nSelect Account Type:\n");
    printf("1. Savings\n");
    printf("2. Current\n");
    printf("Enter choice: ");

    int choice;
    scanf("%d", &choice);

    if (choice == 1)
    {
        strcpy(customer->accountType, "Savings");
    }
    else if (choice == 2)
    {
        strcpy(customer->accountType, "Current");
    }
    else
    {
        printf("\nInvalid account type!\n");
        return;
    }

    printf("\nEnter Initial Deposit (Minimum Rs.2000): ");
    scanf("%lf", &initialDeposit);

    if (initialDeposit < 2000)
    {
        printf("\nMinimum initial deposit must be Rs.2000!\n");
        return;
    }

    customer->accountNumber = generateAccountNumber();
    customer->pin = generatePIN();

    customer->balance = initialDeposit;
    customer->history = NULL;

    //add initial deposit to transaction history 
    addTransaction(customer, "Deposit", initialDeposit);

    accountCount++;

    printf("\nAccount Created Successfully!\n");
    printf("\nAccount Number : %lld\n", customer->accountNumber);
    printf("PIN            : %04d\n", customer->pin);
    printf("Account Type   : %s\n", customer->accountType);
    printf("Balance        : Rs. %.2lf\n", customer->balance);
}

