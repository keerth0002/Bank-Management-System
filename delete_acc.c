
#include "banking.h"

void deleteAccount(void)
{
    long long accountNumber;
    int pin;
    char confirmation;

    int index;

    struct Customer *customer;

    printf("\n========== DELETE ACCOUNT ==========\n");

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

    printf("\nCustomer Name: %s\n", customer->name);
    printf("Account Number: %lld\n", customer->accountNumber);

    printf("\nAre you sure you want to delete this account? (Y/N): ");
    scanf(" %c", &confirmation);

    if (confirmation != 'Y' && confirmation != 'y')
    {
        printf("\nAccount Deletion Cancelled!\n");
       
       
return;
    }

    //find customer position in array 
    index = (int)(customer - customers);

  
  
    //free transaction linked list 
    struct Transaction *temp;
    struct Transaction *current = customer->history;

    while (current != NULL)
    {
        temp = current;
        current = current->next;
     
     	free(temp);
    }

    //shift remaining customer records 
    for (int i = index; i < accountCount - 1; i++)
    {
        customers[i] = customers[i + 1];
    }

    accountCount--;



    //clear last unused array position 
    memset(&customers[accountCount], 0,
           sizeof(struct Customer));

    printf("\nAccount Deleted Successfully!\n");
}

