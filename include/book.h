#ifndef BOOK_H  // it means if book.h is not defined then run the code till endif
#define BOOK_H
typedef struct {
    int id;
    char title [100];
    char author [100];
    int count; // 0 if not others if yes
} book;


void addBook(); //declared that we have function named addBook etc

void viewBook();

void searchBook();
#endif