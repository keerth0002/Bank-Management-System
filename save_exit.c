
#include "banking.h"

// structure used to save customer details 
struct CustomerFile
{
    char name[50];
    char address[100];
    char phone[15];
    char email[50];

    long long accountNumber;
    int pin;

    char accountType[20];
    char dob[15];

    double balance;
};

// structure used to save transaction details 
struct TransactionFile
{
    int transactionID;
    char type[20];
    double amount;
    double balanceAfter;
};

//save customer and transaction details 
void saveData(void)
{
    FILE *fp;
    int i;
    int transactionCount;

    struct CustomerFile customerData;
    struct TransactionFile transactionData;
    struct Transaction *temp;

    fp = fopen("customersDetails.dat", "wb");

    if (fp == NULL)
    {
        printf("\nUnable to open file for saving!\n");
        return;
    }

    //save total number of accounts 
    fwrite(&accountCount, sizeof(int), 1, fp);

    for (i = 0; i < accountCount; i++)
    {
        //copy customer details 
        snprintf(customerData.name, sizeof(customerData.name),
                 "%s", customers[i].name);

        snprintf(customerData.address, sizeof(customerData.address),
                 "%s", customers[i].address);

        snprintf(customerData.phone, sizeof(customerData.phone),
                 "%s", customers[i].phone);

        snprintf(customerData.email, sizeof(customerData.email),
                 "%s", customers[i].email);

        customerData.accountNumber = customers[i].accountNumber;
        customerData.pin = customers[i].pin;

        snprintf(customerData.accountType, sizeof(customerData.accountType),
                 "%s", customers[i].accountType);

        snprintf(customerData.dob, sizeof(customerData.dob),
                 "%s", customers[i].dob);

        customerData.balance = customers[i].balance;

        //write customer details 
        fwrite(&customerData, sizeof(customerData), 1, fp);

        //count transactions 
        transactionCount = 0;
        temp = customers[i].history;

        while (temp != NULL)
        {
            transactionCount++;
            temp = temp->next;
        }

        //save transaction count 
        fwrite(&transactionCount, sizeof(int), 1, fp);

        //save each transaction 
        temp = customers[i].history;

        while (temp != NULL)
        {
            transactionData.transactionID = temp->transactionID;

            snprintf(transactionData.type, sizeof(transactionData.type),
                     "%s", temp->type);

            transactionData.amount = temp->amount;
            transactionData.balanceAfter = temp->balanceAfter;

            fwrite(&transactionData, sizeof(transactionData), 1, fp);

            temp = temp->next;
        }
    }

    fclose(fp);

    printf("\nCustomer details saved successfully!\n");
}

//load customer and transaction details 
void loadData(void)
{
    FILE *fp;
    int i;
    int transactionCount;
    int j;

    struct CustomerFile customerData;
    struct TransactionFile transactionData;

    struct Transaction *newTransaction;
    struct Transaction *lastTransaction;

    fp = fopen("customersDetails.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo previous account data found.\n");
        return;
    }

    //read total number of accounts 
    if (fread(&accountCount, sizeof(int), 1, fp) != 1 ||
        accountCount < 0 || accountCount > MAX_ACCOUNTS)
    {
        printf("\nInvalid or corrupted account data!\n");
        accountCount = 0;
        fclose(fp);
        return;
    }

    nextTransactionID = 1;

    for (i = 0; i < accountCount; i++)
    {
        if (fread(&customerData, sizeof(customerData), 1, fp) != 1)
        {
            printf("\nError reading customer data!\n");
            accountCount = i;
            fclose(fp);
            return;
        }

        //restore customer details
        snprintf(customers[i].name, sizeof(customers[i].name),
                 "%s", customerData.name);

        snprintf(customers[i].address, sizeof(customers[i].address),
                 "%s", customerData.address);

        snprintf(customers[i].phone, sizeof(customers[i].phone),
                 "%s", customerData.phone);

        snprintf(customers[i].email, sizeof(customers[i].email),
                 "%s", customerData.email);

        customers[i].accountNumber = customerData.accountNumber;
        customers[i].pin = customerData.pin;

        snprintf(customers[i].accountType, sizeof(customers[i].accountType),
                 "%s", customerData.accountType);

        snprintf(customers[i].dob, sizeof(customers[i].dob),
                 "%s", customerData.dob);

        customers[i].balance = customerData.balance;

        //initialize linked list 
        customers[i].history = NULL;
        lastTransaction = NULL;

        //read transaction count 
        if (fread(&transactionCount, sizeof(int), 1, fp) != 1 ||
            transactionCount < 0)
        {
            printf("\nError reading transaction count!\n");
            accountCount = i + 1;
            fclose(fp);
            return;
        }

        //rebuild transaction linked list 
        for (j = 0; j < transactionCount; j++)
        {
            if (fread(&transactionData, sizeof(transactionData), 1, fp) != 1)
            {
                printf("\nError reading transaction data!\n");
                accountCount = i + 1;
                fclose(fp);
                return;
            }

            newTransaction = malloc(sizeof(struct Transaction));

            if (newTransaction == NULL)
            {
                printf("\nMemory allocation failed!\n");
                fclose(fp);
                return;
            }

            newTransaction->transactionID = transactionData.transactionID;

            snprintf(newTransaction->type, sizeof(newTransaction->type),
                     "%s", transactionData.type);

            newTransaction->amount = transactionData.amount;
            newTransaction->balanceAfter = transactionData.balanceAfter;
            newTransaction->next = NULL;

            if (customers[i].history == NULL)
            {
                customers[i].history = newTransaction;
            }
            else
            {
                lastTransaction->next = newTransaction;
            }

            lastTransaction = newTransaction;

            if (transactionData.transactionID >= nextTransactionID)
            {
                nextTransactionID = transactionData.transactionID + 1;
            }
        }
    }

    fclose(fp);

    printf("\nCustomer data loaded successfully!\n");
}

