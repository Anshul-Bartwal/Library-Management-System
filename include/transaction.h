#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <time.h>
typedef struct {
    int memberId;
    int bookId;
    time_t issueDate;
    time_t returnDate;
    int returned;
    float fine;
} transaction ;


void issueBook();

void returnBook();

void viewTransactions();
#define TRANSACTION_FILE "../data/transaction.dat"

#endif