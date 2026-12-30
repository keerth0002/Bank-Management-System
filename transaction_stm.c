
#include "banking.h"

//find customer account using account number 
struct Customer *findAccount(long long accountNumber)
{
    int i;

    for (i = 0; i < accountCount; i++)
    {
        if (customers[i].accountNumber == accountNumber)
        {
            return &customers[i];
        }
    }


    return NULL;
}

//add a new transaction to the linked list 
void addTransaction(struct Customer *customer,
                    const char *type, double amount)
{
    struct Transaction *newTransaction;
  
    struct Transaction *temp;

    newTransaction = malloc(sizeof(struct Transaction));

    if (newTransaction == NULL)
    {
       
	    printf("\nMemory allocation failed!\n");
        return;
    }

    newTransaction->transactionID = nextTransactionID++;

    snprintf(newTransaction->type,
             sizeof(newTransaction->type), "%s", type);



    newTransaction->amount = amount;
  
    newTransaction->balanceAfter = customer->balance;
    newTransaction->next = NULL;

    // if linked list is empty 
    if (customer->history == NULL)
    {
      
	    customer->history = newTransaction;
    }
    else
    {
        temp = customer->history;

       
       	// move to the last node 
        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newTransaction;
    }
}


// display transaction history 
void transactionHistory(void)
{
    long long accountNumber;
    int enteredPIN;


    struct Customer *customer;
    struct Transaction *temp;

    printf("\n========== TRANSACTION HISTORY ==========\n");

    printf("\nEnter Account Number: ");
    scanf("%lld", &accountNumber);

    printf("Enter PIN: ");
    scanf("%d", &enteredPIN);

    customer = findAccount(accountNumber);


    if (customer == NULL)
    {
        printf("\nAccount Not Found!\n");
        return;
    }

    if (customer->pin != enteredPIN)
    {
        printf("\nIncorrect PIN!\n");
        return;
    }

    printf("\nCustomer Name: %s\n", customer->name);
    
    printf("Account Number: %lld\n", customer->accountNumber);

    printf("\n---------------------------------------------------------------\n");

    printf("%-15s %-15s %-15s %-15s\n",
           "Transaction ID",
           "Type",
           "Amount",
           "Balance");

    printf("---------------------------------------------------------------\n");

    if (customer->history == NULL)
    {
        printf("\nNo Transaction History Available!\n");
        return;
    }

    temp = customer->history;

    while (temp != NULL)
    {
        printf("%-15d %-15s Rs.%-12.2lf Rs.%-12.2lf\n",
               temp->transactionID,
               temp->type,
               temp->amount,
               temp->balanceAfter);

        temp = temp->next;
    }

    printf("---------------------------------------------------------------\n");
}

//free all transaction linked-list nodes 
void freeTransactionHistory(void)
{
    int i;

    struct Transaction *temp;
    struct Transaction *nextNode;

    for (i = 0; i < accountCount; i++)
    {
        temp = customers[i].history;

        while (temp != NULL)
        {
            nextNode = temp->next;

            free(temp);

            temp = nextNode;
        }

        customers[i].history = NULL;
    }
}

