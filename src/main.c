#include <stdio.h>
#include "../include/book.h"
#include "../include/member.h"
#include "../include/transaction.h"
void bookC(){
    printf("\n-----Book-----\n");
    printf("1. Add book\n");
    printf("2. Search book\n");
    printf("3. View book\n");
    printf("4. Exit\n");
    int bChoice;
    printf("Enter choice: ");
    scanf("%d",&bChoice);

    switch (bChoice)
    {
    case 1:
        addBook();
        break;
    case 2:
        searchBook();
        break;
    case 3:
        viewBook();
    default:
        break;
    }


}

void memberC(){
    printf("\n-----Member-----\n");
    printf("1. Add Member\n");
    printf("2. Search member\n");
    printf("3. View members\n");
    printf("4. Issued Books\n");
    printf("5. Exit\n");
    int bChoice;
    printf("Enter choice: ");
    scanf("%d",&bChoice);

    switch (bChoice)
    {
    case 1:
        addMember();
        break;
    case 2:
        memberDetails(0);
        break;
    case 3:
        viewAll();
        break;
    case 4:
        issuedBooks();
        break;
    default:
        break;
    }


}

void transactionsC(){
    printf("\n-----Transactions-----\n");
    printf("1. Issue Book\n");
    printf("2. Return book\n");
    printf("3. View transactions\n");
    printf("4. Exit\n");
    int tChoice;
    printf("Enter choice: ");
    scanf("%d",&tChoice);

    switch (tChoice)
    {
    case 1:
        issueBook();
        break;
    case 2:
        returnBook();
        break;
    case 3:
        viewTransactions();
    default:
        break;
    }

}
int main(){
    int choice;
    while(1){
        printf("\n--- Library Management ---\n");
        printf("1.Books\n");
        printf("2.Members\n");
        printf("3.Transactions\n");
        printf("4. Exit\n");


        printf("Enter Choice: ");
        scanf("%d",&choice);
        switch (choice){
            case 1 : bookC(); break;
            case 2 : memberC(); break;
            case 3 : transactionsC(); break;
            case 4 : return 0;
            default: printf("Invalid Choice");
        }

    }
}