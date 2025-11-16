#ifndef MEMBER_H
#define MEMBER_H

typedef struct{
    int id;
    char name[100];
    int booksIssued[10]; //max 10 books can be issued by one person
    int issuedNumber;
    

} member;

void addMember();//left

void removeMember();

void issuedBooks();

int memberDetails(int id);//

void viewAll();//

#endif