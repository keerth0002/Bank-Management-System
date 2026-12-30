


#ifndef BANKING_H
#define BANKING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// maximum number of customer accounts 
#define MAX_ACCOUNTS 100

// transaction linked list structure 
struct Transaction
{
    int transactionID;
    char type[20];

    double amount;
    double balanceAfter;

    struct Transaction *next;
};

//customer account structure 
struct Customer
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

    struct Transaction *history;
};

//array of customer structures 
extern struct Customer customers[MAX_ACCOUNTS];

//total number of customer accounts 
extern int accountCount;

//transaction ID counter 
extern int nextTransactionID;

//account management functions 
void createAccount(void);
void updateAccount(void);
void deleteAccount(void);
void viewAccount(void);
void viewAllAccounts(void);

//deposit and withdrawal functions 
void depositMoney(void);
void withdrawMoney(void);

//transaction history function 
void transactionHistory(void);

//file handling functions 
void saveData(void);
void loadData(void);

//linked list function 
void addTransaction(struct Customer *customer,
                    const char *type, double amount);

//find customer account 
struct Customer *findAccount(long long accountNumber);

//free transaction linked lists 
void freeTransactionHistory(void);

#endif

