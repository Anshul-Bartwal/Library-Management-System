#include <stdio.h>
#include <string.h>
#include "../include/book.h"

#define BOOK_FILE "../data/books.dat" //for adding data 


void addBook(){
    printf("Add Book\n");
    FILE *pFile = fopen(BOOK_FILE,"ab");
    if (!pFile){
        printf("Error opening the file ");
        return;
    }

    book b;
    printf("Enter Book id: ");
    scanf("%d",&b.id);

    getchar();
    printf("Enter Book Name: ");
    fgets(b.title,sizeof(b.title),stdin);
    b.title[strcspn(b.title,"\n")] = '\0'; //removes \n from word

    printf("Enter Book author: ");
    fgets(b.author,sizeof(b.author),stdin);
    b.author[strcspn(b.author,"\n")] = '\0';

    printf("Enter Book Count: ");
    scanf("%d",&b.count);

    fwrite(&b,sizeof(book),1,pFile);  // frwite(what to insert,size of insetion, how many blocks will it take,filePointer)


    fclose(pFile);
}

void searchBook(){
    printf("Search Book\n");
    FILE *pFile = fopen(BOOK_FILE,"rb");

    if (!pFile){
        printf("Couldn't find books");
        return;
    }
    book b;
    int id;
    int found=0;
    printf("Enter ID to find: ");
    scanf("%d",&id);
    while (fread(&b,sizeof(book),1,pFile)== 1){
        if (b.id == id){
            printf("\nFound book\n");
            printf("\n%-5d %-25s %-20s %-10d\n",b.id,b.title, b.author , b.count);
            break;
        }
    }

    fclose(pFile);


}

void viewBook(){
    printf("View book\n");
    FILE *pFile = fopen(BOOK_FILE,"rb");

    if (!pFile){
        printf("Couldn't find file");
        return;
    }
    book b;
    printf("\n%-5s %-25s %-20s %-10s\n","ID","Title", "Author" , "Count");
    printf("-------------------------------------------------------------\n");
    
    while(fread(&b,sizeof(book),1,pFile) == 1){
        printf("\n%-5d %-25s %-20s %-10d\n",b.id,b.title, b.author , b.count);

    }

    fclose(pFile);


}